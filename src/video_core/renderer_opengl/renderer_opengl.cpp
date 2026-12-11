// Copyright 2014-2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <algorithm>
#include <cmath>
#include "common/logging/log.h"
#include "common/microprofile.h"
#include "common/settings.h"
#include "core/core.h"
#include "core/frontend/emu_window.h"
#include "core/frontend/framebuffer_layout.h"
#include "core/memory.h"
#include "video_core/pica/pica_core.h"
#include "video_core/renderer_opengl/gl_state.h"
#include "video_core/renderer_opengl/gl_texture_mailbox.h"
#include "video_core/renderer_opengl/post_processing_opengl.h"
#include "video_core/renderer_opengl/renderer_opengl.h"
#include "video_core/shader/generator/glsl_shader_gen.h"
#include "video_core/window_adaptation_filter.h"

#include "video_core/host_shaders/opengl_present_anaglyph_frag.h"
#include "video_core/host_shaders/opengl_present_frag.h"
#include "video_core/host_shaders/opengl_present_interlaced_frag.h"
#include "video_core/host_shaders/opengl_present_vert.h"
#include "video_core/host_shaders/window_adaptation/opengl_bicubic_frag.h"
#include "video_core/host_shaders/window_adaptation/opengl_fsr_easu_frag.h"
#include "video_core/host_shaders/window_adaptation/opengl_fsr_fallback_frag.h"
#include "video_core/host_shaders/window_adaptation/opengl_fsr_rcas_frag.h"
#include "video_core/host_shaders/window_adaptation/opengl_lanczos_frag.h"

namespace OpenGL {

MICROPROFILE_DEFINE(OpenGL_RenderFrame, "OpenGL", "Render Frame", MP_RGB(128, 128, 64));
MICROPROFILE_DEFINE(OpenGL_WaitPresent, "OpenGL", "Wait For Present", MP_RGB(128, 128, 128));

/**
 * Vertex structure that the drawn screen rectangles are composed of.
 */
struct ScreenRectVertex {
    ScreenRectVertex() = default;
    ScreenRectVertex(GLfloat x, GLfloat y, GLfloat u, GLfloat v) {
        position[0] = x;
        position[1] = y;
        tex_coord[0] = u;
        tex_coord[1] = v;
    }

    std::array<GLfloat, 2> position{};
    std::array<GLfloat, 2> tex_coord{};
};

/**
 * Defines a 1:1 pixel ortographic projection matrix with (0,0) on the top-left
 * corner and (width, height) on the lower-bottom.
 *
 * The projection part of the matrix is trivial, hence these operations are represented
 * by a 3x2 matrix.
 *
 * @param flipped Whether the frame should be flipped upside down.
 */
static std::array<GLfloat, 3 * 2> MakeOrthographicMatrix(const float width, const float height,
                                                         bool flipped) {

    std::array<GLfloat, 3 * 2> matrix; // Laid out in column-major order

    // Last matrix row is implicitly assumed to be [0, 0, 1].
    if (flipped) {
        // clang-format off
        matrix[0] = 2.f / width; matrix[2] = 0.f;           matrix[4] = -1.f;
        matrix[1] = 0.f;         matrix[3] = 2.f / height;  matrix[5] = -1.f;
        // clang-format on
    } else {
        // clang-format off
        matrix[0] = 2.f / width; matrix[2] = 0.f;           matrix[4] = -1.f;
        matrix[1] = 0.f;         matrix[3] = -2.f / height; matrix[5] = 1.f;
        // clang-format on
    }

    return matrix;
}

RendererOpenGL::RendererOpenGL(Core::System& system, Pica::PicaCore& pica_,
                               Frontend::EmuWindow& window, Frontend::EmuWindow* secondary_window)
    : VideoCore::RendererBase{system, window, secondary_window}, pica{pica_},
      rasterizer{system.Memory(), pica, system.CustomTexManager(), *this, driver},
      frame_dumper{system, window} {
    const bool has_debug_tool = driver.HasDebugTool();
    window.mailbox = std::make_unique<OGLTextureMailbox>(has_debug_tool);
    if (secondary_window) {
        secondary_window->mailbox = std::make_unique<OGLTextureMailbox>(has_debug_tool);
    }
    frame_dumper.mailbox = std::make_unique<OGLVideoDumpingMailbox>();
    InitOpenGLObjects();
}

RendererOpenGL::~RendererOpenGL() {
    if (previous_game_frame_fence) {
        glDeleteSync(previous_game_frame_fence);
    }
}

void RendererOpenGL::SwapBuffers() {
    system.perf_stats->StartSwap();
    // Maintain the rasterizer's state as a priority
    OpenGLState prev_state = OpenGLState::GetCurState();
    state.Apply();

    render_window.SetupFramebuffer();

    PrepareRendertarget();
    RenderScreenshot();
#ifdef HAVE_LIBRETRO
    DrawScreens(render_window.GetFramebufferLayout(), false);
    render_window.SwapBuffers();
#else

    const bool present_to_screen = !Settings::values.use_skip_duplicate_frames.GetValue() ||
                                   Core::PerfStats::game_frames_updated;

    if (present_to_screen) {
        const auto& main_layout = render_window.GetFramebufferLayout();
        RenderToMailbox(main_layout, render_window.mailbox, false);
    }

#ifdef ANDROID
    // On Android, if secondary_window is defined at all,
    // it means we have a second display
    if (secondary_window) {
        if (present_to_screen) {
            const auto& secondary_layout = secondary_window->GetFramebufferLayout();
            RenderToMailbox(secondary_layout, secondary_window->mailbox, false);
        }
        secondary_window->PollEvents();
    }
#else
    if (Settings::values.layout_option.GetValue() == Settings::LayoutOption::SeparateWindows) {
        ASSERT(secondary_window);
        if (present_to_screen) {
            const auto& secondary_layout = secondary_window->GetFramebufferLayout();
            RenderToMailbox(secondary_layout, secondary_window->mailbox, false);
        }
        secondary_window->PollEvents();
    }
#endif

    if (present_to_screen) {
        Core::PerfStats::game_frames_updated = false;
    }

    // The video dumper must receive exactly one frame per swap regardless of the "Skip Presenting
    // Duplicate Frames" setting.
    if (frame_dumper.IsDumping()) {
        try {
            RenderToMailbox(frame_dumper.GetLayout(), frame_dumper.mailbox, true);
        } catch (const OGLTextureMailboxException& exception) {
            LOG_DEBUG(Render_OpenGL, "Frame dumper exception caught: {}", exception.what());
        }
    }
#endif

    system.perf_stats->EndSwap();
    EndFrame();
    prev_state.Apply();
    rasterizer.TickFrame();
}

void RendererOpenGL::LimitFramesAheadOfGpu() {
    const GLsync game_frame_fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    glFlush();
    if (previous_game_frame_fence) {
        glClientWaitSync(previous_game_frame_fence, 0, GL_TIMEOUT_IGNORED);
        glDeleteSync(previous_game_frame_fence);
    }
    previous_game_frame_fence = game_frame_fence;
}

void RendererOpenGL::RenderScreenshot() {
    if (settings.screenshot_requested.exchange(false)) {
        // Draw this frame to the screenshot framebuffer
        screenshot_framebuffer.Create();
        GLuint old_read_fb = state.draw.read_framebuffer;
        GLuint old_draw_fb = state.draw.draw_framebuffer;
        state.draw.read_framebuffer = state.draw.draw_framebuffer = screenshot_framebuffer.handle;
        state.Apply();

        // Compose with the ambient instance that belongs to the captured window, so the
        // screenshot matches the composition that window is presenting.
        AmbientBlur* old_ambient = active_ambient;
        active_ambient = settings.screenshot_is_secondary ? &secondary_ambient : &main_ambient;

        const Layout::FramebufferLayout layout{settings.screenshot_framebuffer_layout};

        GLuint renderbuffer;
        glGenRenderbuffers(1, &renderbuffer);
        glBindRenderbuffer(GL_RENDERBUFFER, renderbuffer);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_RGB8, layout.width, layout.height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER,
                                  renderbuffer);

        DrawScreens(layout, false);

        glReadPixels(0, 0, layout.width, layout.height, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV,
                     settings.screenshot_bits);

        screenshot_framebuffer.Release();
        state.draw.read_framebuffer = old_read_fb;
        state.draw.draw_framebuffer = old_draw_fb;
        state.Apply();
        glDeleteRenderbuffers(1, &renderbuffer);
        active_ambient = old_ambient;

        settings.screenshot_complete_callback(true);
    }
}

void RendererOpenGL::PrepareRendertarget() {
    const auto& framebuffer_config = pica.regs.framebuffer_config;
    const auto& regs_lcd = pica.regs_lcd;
    for (u32 i = 0; i < 3; i++) {
        const u32 fb_id = i == 2 ? 1 : 0;
        const auto& framebuffer = framebuffer_config[fb_id];
        auto& texture = screen_infos[i].texture;

        const auto color_fill = fb_id == 0 ? regs_lcd.color_fill_top : regs_lcd.color_fill_bottom;
        if (color_fill.is_enabled) {
            // Resize the texture to let it be reconfigured
            texture.width = 1;
            texture.height = 1;
        }

        if (texture.width != framebuffer.width || texture.height != framebuffer.height ||
            texture.format != framebuffer.color_format) {
            ConfigureFramebufferTexture(texture, framebuffer, color_fill);
        }
        LoadFBToScreenInfo(framebuffer, screen_infos[i], i == 1, color_fill);
    }
}

void RendererOpenGL::RenderToMailbox(const Layout::FramebufferLayout& layout,
                                     std::unique_ptr<Frontend::TextureMailbox>& mailbox,
                                     bool flipped) {
    if (secondary_window != nullptr && &mailbox == &secondary_window->mailbox) {
        active_ambient = &secondary_ambient;
    } else if (&mailbox == &frame_dumper.mailbox) {
        // The dumper composes its own frames at a different size. Reusing the
        // presentation instance would advance its temporal history twice per
        // swap and could reallocate its textures every frame.
        active_ambient = &dump_ambient;
    } else {
        active_ambient = &main_ambient;
    }
    Frontend::Frame* frame;
    {
        MICROPROFILE_SCOPE(OpenGL_WaitPresent);

        frame = mailbox->GetRenderFrame();

        // Clean up sync objects before drawing

        // INTEL driver workaround. We can't delete the previous render sync object until we are
        // sure that the presentation is done
        if (frame->present_fence) {
            glClientWaitSync(frame->present_fence, 0, GL_TIMEOUT_IGNORED);
        }

        // delete the draw fence if the frame wasn't presented
        if (frame->render_fence) {
            glDeleteSync(frame->render_fence);
            frame->render_fence = nullptr;
        }

        // wait for the presentation to be done
        if (frame->present_fence) {
            glWaitSync(frame->present_fence, 0, GL_TIMEOUT_IGNORED);
            glDeleteSync(frame->present_fence);
            frame->present_fence = nullptr;
        }
    }

    {
        MICROPROFILE_SCOPE(OpenGL_RenderFrame);
        // Recreate the frame if the size of the window has changed
        if (layout.width != frame->width || layout.height != frame->height) {
            LOG_DEBUG(Render_OpenGL, "Reloading render frame");
            mailbox->ReloadRenderFrame(frame, layout.width, layout.height);
        }

        state.draw.draw_framebuffer = frame->render.handle;
        state.Apply();
        DrawScreens(layout, flipped);
        // Create a fence for the frontend to wait on and swap this frame to OffTex
        frame->render_fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
        glFlush();
        mailbox->ReleaseRenderFrame(frame);
    }
}

/**
 * Loads framebuffer from emulated memory into the active OpenGL texture.
 */
void RendererOpenGL::LoadFBToScreenInfo(const Pica::FramebufferConfig& framebuffer,
                                        ScreenInfo& screen_info, bool right_eye,
                                        const Pica::ColorFill& color_fill) {

    if (framebuffer.address_right1 == 0 || framebuffer.address_right2 == 0)
        right_eye = false;

    const PAddr framebuffer_addr =
        framebuffer.active_fb == 0
            ? (!right_eye ? framebuffer.address_left1 : framebuffer.address_right1)
            : (!right_eye ? framebuffer.address_left2 : framebuffer.address_right2);

    LOG_TRACE(Render_OpenGL, "0x{:08x} bytes from 0x{:08x}({}x{}), fmt {:x}",
              framebuffer.stride * framebuffer.height, framebuffer_addr, framebuffer.width.Value(),
              framebuffer.height.Value(), framebuffer.format);

    int bpp = Pica::BytesPerPixel(framebuffer.color_format);
    std::size_t pixel_stride = framebuffer.stride / bpp;

    // OpenGL only supports specifying a stride in units of pixels, not bytes, unfortunately
    ASSERT(pixel_stride * bpp == framebuffer.stride);

    // Ensure no bad interactions with GL_UNPACK_ALIGNMENT, which by default
    // only allows rows to have a memory alignement of 4.
    ASSERT(pixel_stride % 4 == 0);

    if (color_fill.is_enabled ||
        !rasterizer.AccelerateDisplay(framebuffer, framebuffer_addr, static_cast<u32>(pixel_stride),
                                      screen_info)) {
        u32 width = framebuffer.width;
        u32 height = framebuffer.height;
        u8 fill_pixel[3];
        // Reset the screen info's display texture to its own permanent texture
        screen_info.display_texture = screen_info.texture.resource.handle;
        screen_info.display_texcoords = Common::Rectangle<f32>(0.f, 0.f, 1.f, 1.f);

        rasterizer.FlushRegion(framebuffer_addr, framebuffer.stride * framebuffer.height);

        u8* framebuffer_data = system.Memory().GetPhysicalPointer(framebuffer_addr);

        if (color_fill.is_enabled) {
            memcpy(fill_pixel, color_fill.AsVector().AsArray(), sizeof(fill_pixel));
            framebuffer_data = fill_pixel;
            width = 1;
            height = 1;
            pixel_stride = 0;
        }

        state.texture_units[0].texture_2d = screen_info.texture.resource.handle;
        state.Apply();

        glActiveTexture(GL_TEXTURE0);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint)pixel_stride);

        // Update existing texture
        // TODO: Test what happens on hardware when you change the framebuffer dimensions so that
        //       they differ from the LCD resolution.
        // TODO: Applications could theoretically crash Citra here by specifying too large
        //       framebuffer sizes. We should make sure that this cannot happen.
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, screen_info.texture.gl_format,
                        screen_info.texture.gl_type, framebuffer_data);

        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        state.texture_units[0].texture_2d = 0;
        state.Apply();
    }
}

/**
 * Initializes the OpenGL state and creates persistent objects.
 */
void RendererOpenGL::InitOpenGLObjects() {
    glClearColor(Settings::values.bg_red.GetValue(), Settings::values.bg_green.GetValue(),
                 Settings::values.bg_blue.GetValue(), 1.0f);

    for (std::size_t i = 0; i < samplers.size(); i++) {
        samplers[i].Create();
        glSamplerParameteri(samplers[i].handle, GL_TEXTURE_MIN_FILTER,
                            i == 0 ? GL_NEAREST : GL_LINEAR);
        glSamplerParameteri(samplers[i].handle, GL_TEXTURE_MAG_FILTER,
                            i == 0 ? GL_NEAREST : GL_LINEAR);
        glSamplerParameteri(samplers[i].handle, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glSamplerParameteri(samplers[i].handle, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    adaptation_programs[0].Create(HostShaders::OPENGL_PRESENT_VERT,
                                  HostShaders::OPENGL_BICUBIC_FRAG);
    adaptation_programs[1].Create(HostShaders::OPENGL_PRESENT_VERT,
                                  HostShaders::OPENGL_LANCZOS_FRAG);
    adaptation_programs[2].Create(HostShaders::OPENGL_PRESENT_VERT,
                                  HostShaders::OPENGL_FSR_EASU_FRAG);
    adaptation_programs[3].Create(HostShaders::OPENGL_PRESENT_VERT,
                                  HostShaders::OPENGL_FSR_RCAS_FRAG);
    adaptation_programs[4].Create(HostShaders::OPENGL_PRESENT_VERT,
                                  HostShaders::OPENGL_FSR_FALLBACK_FRAG);
    // A device without FP32 shader support cannot run the FSR 1 passes. Keep the
    // capability flag false so every shader filter resolves to Bilinear instead
    // of drawing with a broken program.
    shader_pass_supported = true;
    for (const auto& program : adaptation_programs) {
        if (program.handle == 0) {
            shader_pass_supported = false;
            continue;
        }
        GLint link_status = GL_FALSE;
        glGetProgramiv(program.handle, GL_LINK_STATUS, &link_status);
        if (link_status != GL_TRUE) {
            shader_pass_supported = false;
        }
    }
    if (!shader_pass_supported) {
        LOG_ERROR(Render_OpenGL,
                  "Window adaptation shaders failed to link; shader filters fall back to Bilinear");
    }
    for (std::size_t i = 0; i < adaptation_programs.size(); ++i) {
        adaptation_modelview_matrix[i] =
            glGetUniformLocation(adaptation_programs[i].handle, "modelview_matrix");
        adaptation_i_resolution[i] =
            glGetUniformLocation(adaptation_programs[i].handle, "i_resolution");
        adaptation_o_resolution[i] =
            glGetUniformLocation(adaptation_programs[i].handle, "o_resolution");
    }
    adaptation_fsr_sharpness = glGetUniformLocation(adaptation_programs[3].handle, "fsr_sharpness");
    adaptation_source_rect = glGetUniformLocation(adaptation_programs[2].handle, "source_rect");
    adaptation_source_orientation =
        glGetUniformLocation(adaptation_programs[2].handle, "source_orientation");

    main_ambient.Init();
    secondary_ambient.Init();
    dump_ambient.Init();

    ReloadShader(Settings::values.render_3d.GetValue());

    // Generate VBO handle for drawing
    vertex_buffer.Create();

    // Generate VAO
    vertex_array.Create();

    state.draw.vertex_array = vertex_array.handle;
    state.draw.vertex_buffer = vertex_buffer.handle;
    state.draw.uniform_buffer = 0;
    state.Apply();

    // Attach vertex data to VAO
    glBufferData(GL_ARRAY_BUFFER, sizeof(ScreenRectVertex) * 4, nullptr, GL_STREAM_DRAW);
    glVertexAttribPointer(attrib_position, 2, GL_FLOAT, GL_FALSE, sizeof(ScreenRectVertex),
                          (GLvoid*)offsetof(ScreenRectVertex, position));
    glVertexAttribPointer(attrib_tex_coord, 2, GL_FLOAT, GL_FALSE, sizeof(ScreenRectVertex),
                          (GLvoid*)offsetof(ScreenRectVertex, tex_coord));
    glEnableVertexAttribArray(attrib_position);
    glEnableVertexAttribArray(attrib_tex_coord);

    // Allocate textures for each screen
    for (auto& screen_info : screen_infos) {
        screen_info.texture.resource.Create();

        // Allocation of storage is deferred until the first frame, when we
        // know the framebuffer size.

        state.texture_units[0].texture_2d = screen_info.texture.resource.handle;
        state.Apply();

        glActiveTexture(GL_TEXTURE0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        screen_info.display_texture = screen_info.texture.resource.handle;
    }

    state.texture_units[0].texture_2d = 0;
    state.Apply();
}

void RendererOpenGL::ReloadShader(Settings::StereoRenderOption render_3d) {
    // Link shaders and get variable locations
    std::string shader_data = fragment_shader_precision_OES;
    if (render_3d == Settings::StereoRenderOption::Anaglyph) {
        if (Settings::values.anaglyph_shader_name.GetValue() == "Dubois (builtin)") {
            shader_data += HostShaders::OPENGL_PRESENT_ANAGLYPH_FRAG;
        } else {
            std::string shader_text = OpenGL::GetPostProcessingShaderCode(
                true, Settings::values.anaglyph_shader_name.GetValue());
            if (shader_text.empty()) {
                // Should probably provide some information that the shader couldn't load
                shader_data += HostShaders::OPENGL_PRESENT_ANAGLYPH_FRAG;
            } else {
                shader_data += shader_text;
            }
        }
    } else if (render_3d == Settings::StereoRenderOption::Interlaced ||
               render_3d == Settings::StereoRenderOption::ReverseInterlaced) {
        shader_data += HostShaders::OPENGL_PRESENT_INTERLACED_FRAG;
    } else {
        if (Settings::values.pp_shader_name.GetValue() == "None (builtin)") {
            shader_data += HostShaders::OPENGL_PRESENT_FRAG;
        } else {
            std::string shader_text = OpenGL::GetPostProcessingShaderCode(
                false, Settings::values.pp_shader_name.GetValue());
            if (shader_text.empty()) {
                // Should probably provide some information that the shader couldn't load
                shader_data += HostShaders::OPENGL_PRESENT_FRAG;
            } else {
                shader_data += shader_text;
            }
        }
    }
    shader.Create(HostShaders::OPENGL_PRESENT_VERT, shader_data);
    state.draw.shader_program = shader.handle;
    state.Apply();
    uniform_modelview_matrix = glGetUniformLocation(shader.handle, "modelview_matrix");
    uniform_color_texture = glGetUniformLocation(shader.handle, "color_texture");
    if (render_3d == Settings::StereoRenderOption::Anaglyph ||
        render_3d == Settings::StereoRenderOption::Interlaced ||
        render_3d == Settings::StereoRenderOption::ReverseInterlaced) {
        uniform_color_texture_r = glGetUniformLocation(shader.handle, "color_texture_r");
    }
    if (render_3d == Settings::StereoRenderOption::Interlaced ||
        render_3d == Settings::StereoRenderOption::ReverseInterlaced) {
        GLuint uniform_reverse_interlaced =
            glGetUniformLocation(shader.handle, "reverse_interlaced");
        if (render_3d == Settings::StereoRenderOption::ReverseInterlaced)
            glUniform1i(uniform_reverse_interlaced, 1);
        else
            glUniform1i(uniform_reverse_interlaced, 0);
    }
    uniform_i_resolution = glGetUniformLocation(shader.handle, "i_resolution");
    uniform_o_resolution = glGetUniformLocation(shader.handle, "o_resolution");
    uniform_layer = glGetUniformLocation(shader.handle, "layer");
    attrib_position = glGetAttribLocation(shader.handle, "vert_position");
    attrib_tex_coord = glGetAttribLocation(shader.handle, "vert_tex_coord");
}

void RendererOpenGL::ConfigureFramebufferTexture(TextureInfo& texture,
                                                 const Pica::FramebufferConfig& framebuffer,
                                                 const Pica::ColorFill& color_fill) {
    Pica::PixelFormat format = framebuffer.color_format;
    GLint internal_format{};
    u32 width, height;

    texture.format = format;
    width = texture.width = framebuffer.width;
    height = texture.height = framebuffer.height;
    if (color_fill.is_enabled) {
        width = 1;
        height = 1;
        format = Pica::PixelFormat::RGB8;
    }

    switch (format) {
    case Pica::PixelFormat::RGBA8:
        internal_format = GL_RGBA;
        texture.gl_format = GL_RGBA;
        texture.gl_type = driver.IsOpenGLES() ? GL_UNSIGNED_BYTE : GL_UNSIGNED_INT_8_8_8_8;
        break;

    case Pica::PixelFormat::RGB8:
        // This pixel format uses BGR since GL_UNSIGNED_BYTE specifies byte-order, unlike every
        // specific OpenGL type used in this function using native-endian (that is, little-endian
        // mostly everywhere) for words or half-words.
        // TODO: check how those behave on big-endian processors.
        internal_format = GL_RGB;

        // GLES Dosen't support BGR , Use RGB instead
        texture.gl_format = driver.IsOpenGLES() ? GL_RGB : GL_BGR;
        texture.gl_type = GL_UNSIGNED_BYTE;
        break;

    case Pica::PixelFormat::RGB565:
        internal_format = GL_RGB;
        texture.gl_format = GL_RGB;
        texture.gl_type = GL_UNSIGNED_SHORT_5_6_5;
        break;

    case Pica::PixelFormat::RGB5A1:
        internal_format = GL_RGBA;
        texture.gl_format = GL_RGBA;
        texture.gl_type = GL_UNSIGNED_SHORT_5_5_5_1;
        break;

    case Pica::PixelFormat::RGBA4:
        internal_format = GL_RGBA;
        texture.gl_format = GL_RGBA;
        texture.gl_type = GL_UNSIGNED_SHORT_4_4_4_4;
        break;

    default:
        UNIMPLEMENTED();
    }

    state.texture_units[0].texture_2d = texture.resource.handle;
    state.Apply();

    glActiveTexture(GL_TEXTURE0);
    glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height, 0, texture.gl_format,
                 texture.gl_type, nullptr);

    state.texture_units[0].texture_2d = 0;
    state.Apply();
}

void AdaptationTarget::EnsureSize(u32 new_width, u32 new_height) {
    if (new_width == 0 || new_height == 0) {
        return;
    }
    if (texture.handle != 0 && width == new_width && height == new_height) {
        return;
    }

    Release();
    width = new_width;
    height = new_height;

    texture.Create();
    glBindTexture(GL_TEXTURE_2D, texture.handle);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glBindTexture(GL_TEXTURE_2D, 0);

    framebuffer.Create();
    GLint previous_framebuffer = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previous_framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer.handle);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture.handle, 0);
    ASSERT(glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);
    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(previous_framebuffer));
}

void AdaptationTarget::Release() {
    framebuffer.Release();
    texture.Release();
    width = 0;
    height = 0;
}

AdaptationTarget& AdaptationTargetCache::Get(u32 width, u32 height) {
    width = std::max(width, 1u);
    height = std::max(height, 1u);

    for (std::size_t i = 0; i < MAX_TARGETS; ++i) {
        if (targets[i].width == width && targets[i].height == height) {
            last_used[i] = ++clock;
            return targets[i];
        }
    }

    std::size_t index = 0;
    for (std::size_t i = 1; i < MAX_TARGETS; ++i) {
        if (last_used[i] < last_used[index]) {
            index = i;
        }
    }
    last_used[index] = ++clock;
    targets[index].EnsureSize(width, height);
    return targets[index];
}

void AdaptationTargetCache::Release() {
    for (auto& target : targets) {
        target.Release();
    }
    last_used.fill(0);
    clock = 0;
}

namespace {
enum AdaptationProgram : std::size_t {
    AdaptationProgramBicubic = 0,
    AdaptationProgramLanczos = 1,
    AdaptationProgramFsrEasu = 2,
    AdaptationProgramFsrRcas = 3,
    AdaptationProgramFsrFallback = 4,
};

std::array<ScreenRectVertex, 4> BuildScreenRectVertices(float x, float y, float w, float h,
                                                        Layout::DisplayOrientation orientation,
                                                        const Common::Rectangle<float>& texcoords) {
    switch (orientation) {
    case Layout::DisplayOrientation::Landscape:
        return {{
            ScreenRectVertex(x, y, texcoords.bottom, texcoords.left),
            ScreenRectVertex(x + w, y, texcoords.bottom, texcoords.right),
            ScreenRectVertex(x, y + h, texcoords.top, texcoords.left),
            ScreenRectVertex(x + w, y + h, texcoords.top, texcoords.right),
        }};
    case Layout::DisplayOrientation::Portrait:
        return {{
            ScreenRectVertex(x, y, texcoords.bottom, texcoords.right),
            ScreenRectVertex(x + w, y, texcoords.top, texcoords.right),
            ScreenRectVertex(x, y + h, texcoords.bottom, texcoords.left),
            ScreenRectVertex(x + w, y + h, texcoords.top, texcoords.left),
        }};
    case Layout::DisplayOrientation::LandscapeFlipped:
        return {{
            ScreenRectVertex(x, y, texcoords.top, texcoords.right),
            ScreenRectVertex(x + w, y, texcoords.top, texcoords.left),
            ScreenRectVertex(x, y + h, texcoords.bottom, texcoords.right),
            ScreenRectVertex(x + w, y + h, texcoords.bottom, texcoords.left),
        }};
    case Layout::DisplayOrientation::PortraitFlipped:
        return {{
            ScreenRectVertex(x, y, texcoords.top, texcoords.left),
            ScreenRectVertex(x + w, y, texcoords.bottom, texcoords.left),
            ScreenRectVertex(x, y + h, texcoords.top, texcoords.right),
            ScreenRectVertex(x + w, y + h, texcoords.bottom, texcoords.right),
        }};
    default:
        LOG_ERROR(Render_OpenGL, "Unknown DisplayOrientation: {}", orientation);
        return {};
    }
}
} // Anonymous namespace

void RendererOpenGL::RenderAdaptationDraw(AdaptationTarget& target, GLuint source_texture,
                                          const Common::Rectangle<float>& texcoords,
                                          u32 source_width, u32 source_height, float w, float h,
                                          Layout::DisplayOrientation orientation,
                                          std::size_t program_index, GLuint sampler,
                                          float sharpness) {
    const u32 target_width = std::max(1u, static_cast<u32>(std::lround(w)));
    const u32 target_height = std::max(1u, static_cast<u32>(std::lround(h)));
    source_width = std::max(source_width, 1u);
    source_height = std::max(source_height, 1u);

    const auto vertices =
        BuildScreenRectVertices(0.0f, 0.0f, static_cast<float>(target_width),
                                static_cast<float>(target_height), orientation, texcoords);

    const GLuint previous_framebuffer = state.draw.draw_framebuffer;
    const bool blend_was_enabled = state.blend.enabled;
    state.draw.draw_framebuffer = target.framebuffer.handle;
    state.draw.shader_program = adaptation_programs[program_index].handle;
    state.blend.enabled = false;
    state.texture_units[0].texture_2d = source_texture;
    state.texture_units[0].sampler = sampler;
    state.Apply();

    glViewport(0, 0, target_width, target_height);
    // The intermediate keeps the source orientation, which is the same
    // convention used by the conventional Bicubic/Lanczos passes.
    const auto ortho = MakeOrthographicMatrix(static_cast<float>(target_width),
                                              static_cast<float>(target_height), false);
    glUniformMatrix3x2fv(adaptation_modelview_matrix[program_index], 1, GL_FALSE, ortho.data());
    glUniform4f(adaptation_i_resolution[program_index], static_cast<float>(source_width),
                static_cast<float>(source_height), 1.0f / static_cast<float>(source_width),
                1.0f / static_cast<float>(source_height));
    glUniform4f(adaptation_o_resolution[program_index], static_cast<float>(target_width),
                static_cast<float>(target_height), 1.0f / static_cast<float>(target_width),
                1.0f / static_cast<float>(target_height));
    // Only the RCAS program declares this uniform; other programs are skipped so
    // the location index cannot alias one of their uniforms.
    if (program_index == AdaptationProgramFsrRcas) {
        glUniform1f(adaptation_fsr_sharpness, sharpness);
    }
    // Only the EASU program declares these uniforms: they map its screen-aligned
    // sampling into the rotated 3DS source texture and its sub-rectangle.
    if (program_index == AdaptationProgramFsrEasu) {
        glUniform4f(adaptation_source_rect, texcoords.left, texcoords.top, texcoords.right,
                    texcoords.bottom);
        glUniform1i(adaptation_source_orientation, static_cast<GLint>(orientation));
    }

    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices.data());
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    state.texture_units[0].texture_2d = 0;
    state.texture_units[0].sampler = 0;
    state.draw.draw_framebuffer = previous_framebuffer;
    state.blend.enabled = blend_was_enabled;
    state.Apply();
}

void RendererOpenGL::RenderAdaptationPass(AdaptationTarget& target, const ScreenInfo& screen_info,
                                          float w, float h, Layout::DisplayOrientation orientation,
                                          Settings::WindowAdaptationFilter filter) {
    const std::size_t program_index = filter == Settings::WindowAdaptationFilter::Lanczos
                                          ? AdaptationProgramLanczos
                                          : AdaptationProgramBicubic;
    const u32 scale_factor = GetResolutionScaleFactor();
    const u32 source_width = std::max(1u, screen_info.texture.width * scale_factor);
    const u32 source_height = std::max(1u, screen_info.texture.height * scale_factor);
    const GLuint sampler =
        samplers[static_cast<std::size_t>(VideoCore::WindowAdaptationSampler::Nearest)].handle;
    RenderAdaptationDraw(target, screen_info.display_texture, screen_info.display_texcoords,
                         source_width, source_height, w, h, orientation, program_index, sampler,
                         0.0f);
}

GLuint RendererOpenGL::RenderFsrScreen(const ScreenInfo& screen_info, float w, float h,
                                       Layout::DisplayOrientation orientation,
                                       AdaptationTarget& easu_target,
                                       AdaptationTarget& rcas_target) {
    const u32 scale_factor = GetResolutionScaleFactor();
    const u32 source_width = std::max(1u, screen_info.texture.width * scale_factor);
    const u32 source_height = std::max(1u, screen_info.texture.height * scale_factor);
    const GLuint linear =
        samplers[static_cast<std::size_t>(VideoCore::WindowAdaptationSampler::Linear)].handle;
    const GLuint nearest =
        samplers[static_cast<std::size_t>(VideoCore::WindowAdaptationSampler::Nearest)].handle;
    const float sharpness = static_cast<float>(Settings::values.fsr_sharpness.GetValue()) / 100.0f;

    // EASU upscales the screen to the intermediate size; RCAS then sharpens the
    // result in place size-wise and produces the texture sampled by composition.
    RenderAdaptationDraw(easu_target, screen_info.display_texture, screen_info.display_texcoords,
                         source_width, source_height, w, h, orientation, AdaptationProgramFsrEasu,
                         linear, sharpness);
    RenderAdaptationDraw(rcas_target, easu_target.texture.handle,
                         Common::Rectangle<float>(0.0f, 0.0f, 1.0f, 1.0f), easu_target.width,
                         easu_target.height, w, h, orientation, AdaptationProgramFsrRcas, nearest,
                         sharpness);
    return rcas_target.texture.handle;
}

void RendererOpenGL::RestoreWindowState() {
    glViewport(0, 0, layout_width, layout_height);
    state.draw.shader_program = shader.handle;
    state.Apply();
    const auto ortho = MakeOrthographicMatrix(static_cast<float>(layout_width),
                                              static_cast<float>(layout_height), layout_flipped);
    glUniformMatrix3x2fv(uniform_modelview_matrix, 1, GL_FALSE, ortho.data());
}

void RendererOpenGL::DrawAdaptedTexture(GLuint texture, float x, float y, float w, float h) {
    if (w <= 0.0f || h <= 0.0f) {
        return;
    }
    // The adaptation prepass renders with a non-flipped orthographic matrix, so
    // the intermediate stores the top of the screen at t=1. The composition must
    // sample it with an inverted V, independently of `layout_flipped`.
    const std::array<ScreenRectVertex, 4> vertices{{
        ScreenRectVertex(x, y, 0.0f, 1.0f),
        ScreenRectVertex(x + w, y, 1.0f, 1.0f),
        ScreenRectVertex(x, y + h, 0.0f, 0.0f),
        ScreenRectVertex(x + w, y + h, 1.0f, 0.0f),
    }};
    const GLuint sampler =
        samplers[static_cast<std::size_t>(VideoCore::WindowAdaptationSampler::Nearest)].handle;
    glUniform4f(uniform_i_resolution, w, h, 1.0f / w, 1.0f / h);
    glUniform4f(uniform_o_resolution, w, h, 1.0f / w, 1.0f / h);
    state.texture_units[0].texture_2d = texture;
    state.texture_units[0].sampler = sampler;
    state.Apply();

    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices.data());
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    state.texture_units[0].texture_2d = 0;
    state.texture_units[0].sampler = 0;
    state.Apply();
}

bool RendererOpenGL::TryDrawAdaptedScreen(const ScreenInfo& screen_info, float x, float y, float w,
                                          float h, Layout::DisplayOrientation orientation) {
    const auto capabilities = GetWindowAdaptationCapabilities();
    const auto requested = Settings::values.window_adaptation_filter.GetValue();
    if (!VideoCore::UsesWindowAdaptationShaderPass(requested, capabilities)) {
        return false;
    }
    if (w <= 0.0f || h <= 0.0f) {
        return true;
    }

    const auto resolved = VideoCore::ResolveWindowAdaptationFilter(requested, capabilities);
    const u32 target_width = std::max(1u, static_cast<u32>(std::lround(w)));
    const u32 target_height = std::max(1u, static_cast<u32>(std::lround(h)));

    if (resolved == Settings::WindowAdaptationFilter::Fsr1) {
        const u32 scale_factor = GetResolutionScaleFactor();
        const u32 source_width = std::max(1u, screen_info.texture.width * scale_factor);
        const u32 source_height = std::max(1u, screen_info.texture.height * scale_factor);
        const auto [fsr_source_width, fsr_source_height] =
            VideoCore::GetWindowAdaptationLogicalSourceSize(orientation, source_width,
                                                            source_height);
        if (VideoCore::IsWindowAdaptationFsrApplicable(fsr_source_width, fsr_source_height,
                                                       target_width, target_height)) {
            auto& easu_target = adaptation_targets[0].Get(target_width, target_height);
            auto& rcas_target = adaptation_targets[2].Get(target_width, target_height);
            const GLuint texture =
                RenderFsrScreen(screen_info, w, h, orientation, easu_target, rcas_target);
            RestoreWindowState();
            DrawAdaptedTexture(texture, x, y, w, h);
            return true;
        }

        // Downscale, 1:1 and beyond 4x use the bilinear fallback pass.
        auto& target = adaptation_targets[0].Get(target_width, target_height);
        const GLuint linear =
            samplers[static_cast<std::size_t>(VideoCore::WindowAdaptationSampler::Linear)].handle;
        RenderAdaptationDraw(target, screen_info.display_texture, screen_info.display_texcoords,
                             source_width, source_height, w, h, orientation,
                             AdaptationProgramFsrFallback, linear, 0.0f);
        RestoreWindowState();
        DrawAdaptedTexture(target.texture.handle, x, y, w, h);
        return true;
    }

    auto& target = adaptation_targets[0].Get(target_width, target_height);
    RenderAdaptationPass(target, screen_info, w, h, orientation, resolved);

    RestoreWindowState();
    DrawAdaptedTexture(target.texture.handle, x, y, w, h);
    return true;
}

bool RendererOpenGL::TryDrawAdaptedScreenStereo(const ScreenInfo& screen_info_l,
                                                const ScreenInfo& screen_info_r, float x, float y,
                                                float w, float h,
                                                Layout::DisplayOrientation orientation) {
    const auto capabilities = GetWindowAdaptationCapabilities();
    const auto requested = Settings::values.window_adaptation_filter.GetValue();
    if (!VideoCore::UsesWindowAdaptationShaderPass(requested, capabilities)) {
        return false;
    }
    if (w <= 0.0f || h <= 0.0f) {
        return true;
    }

    const auto resolved = VideoCore::ResolveWindowAdaptationFilter(requested, capabilities);
    const u32 target_width = std::max(1u, static_cast<u32>(std::lround(w)));
    const u32 target_height = std::max(1u, static_cast<u32>(std::lround(h)));

    if (resolved == Settings::WindowAdaptationFilter::Fsr1) {
        const auto render_eye = [&](const ScreenInfo& info, std::size_t easu_index,
                                    std::size_t rcas_index) {
            const u32 scale_factor = GetResolutionScaleFactor();
            const u32 source_width = std::max(1u, info.texture.width * scale_factor);
            const u32 source_height = std::max(1u, info.texture.height * scale_factor);
            const auto [fsr_source_width, fsr_source_height] =
                VideoCore::GetWindowAdaptationLogicalSourceSize(orientation, source_width,
                                                                source_height);
            if (VideoCore::IsWindowAdaptationFsrApplicable(fsr_source_width, fsr_source_height,
                                                           target_width, target_height)) {
                auto& easu_target = adaptation_targets[easu_index].Get(target_width, target_height);
                auto& rcas_target = adaptation_targets[rcas_index].Get(target_width, target_height);
                return RenderFsrScreen(info, w, h, orientation, easu_target, rcas_target);
            }

            // Per-eye fallback when the eye cannot be upscaled by FSR 1.
            auto& target = adaptation_targets[easu_index].Get(target_width, target_height);
            const GLuint linear =
                samplers[static_cast<std::size_t>(VideoCore::WindowAdaptationSampler::Linear)]
                    .handle;
            RenderAdaptationDraw(target, info.display_texture, info.display_texcoords, source_width,
                                 source_height, w, h, orientation, AdaptationProgramFsrFallback,
                                 linear, 0.0f);
            return target.texture.handle;
        };

        const GLuint texture_l = render_eye(screen_info_l, 0, 2);
        const GLuint texture_r = render_eye(screen_info_r, 1, 3);

        RestoreWindowState();
        // Sample the intermediate with inverted V: its top content lives at t=1.
        const std::array<ScreenRectVertex, 4> vertices{{
            ScreenRectVertex(x, y, 0.0f, 1.0f),
            ScreenRectVertex(x + w, y, 1.0f, 1.0f),
            ScreenRectVertex(x, y + h, 0.0f, 0.0f),
            ScreenRectVertex(x + w, y + h, 1.0f, 0.0f),
        }};
        const GLuint sampler =
            samplers[static_cast<std::size_t>(VideoCore::WindowAdaptationSampler::Nearest)].handle;
        glUniform4f(uniform_i_resolution, w, h, 1.0f / w, 1.0f / h);
        glUniform4f(uniform_o_resolution, w, h, 1.0f / w, 1.0f / h);
        state.texture_units[0].texture_2d = texture_l;
        state.texture_units[1].texture_2d = texture_r;
        state.texture_units[0].sampler = sampler;
        state.texture_units[1].sampler = sampler;
        state.Apply();

        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices.data());
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        state.texture_units[0].texture_2d = 0;
        state.texture_units[1].texture_2d = 0;
        state.texture_units[0].sampler = 0;
        state.texture_units[1].sampler = 0;
        state.Apply();
        return true;
    }

    auto& target_l = adaptation_targets[0].Get(target_width, target_height);
    auto& target_r = adaptation_targets[1].Get(target_width, target_height);
    RenderAdaptationPass(target_l, screen_info_l, w, h, orientation, resolved);
    RenderAdaptationPass(target_r, screen_info_r, w, h, orientation, resolved);

    RestoreWindowState();
    // The adaptation prepass renders with a non-flipped orthographic matrix, so
    // the intermediate stores the top of the screen at t=1. The composition must
    // sample it with an inverted V, independently of `layout_flipped`.
    const std::array<ScreenRectVertex, 4> vertices{{
        ScreenRectVertex(x, y, 0.0f, 1.0f),
        ScreenRectVertex(x + w, y, 1.0f, 1.0f),
        ScreenRectVertex(x, y + h, 0.0f, 0.0f),
        ScreenRectVertex(x + w, y + h, 1.0f, 0.0f),
    }};
    const GLuint sampler =
        samplers[static_cast<std::size_t>(VideoCore::WindowAdaptationSampler::Nearest)].handle;
    glUniform4f(uniform_i_resolution, w, h, 1.0f / w, 1.0f / h);
    glUniform4f(uniform_o_resolution, w, h, 1.0f / w, 1.0f / h);
    state.texture_units[0].texture_2d = target_l.texture.handle;
    state.texture_units[1].texture_2d = target_r.texture.handle;
    state.texture_units[0].sampler = sampler;
    state.texture_units[1].sampler = sampler;
    state.Apply();

    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices.data());
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    state.texture_units[0].texture_2d = 0;
    state.texture_units[1].texture_2d = 0;
    state.texture_units[0].sampler = 0;
    state.texture_units[1].sampler = 0;
    state.Apply();
    return true;
}

/**
 * Draws a single texture to the emulator window, rotating the texture to correct for the 3DS's LCD
 * rotation.
 */
void RendererOpenGL::DrawSingleScreen(const ScreenInfo& screen_info, float x, float y, float w,
                                      float h, Layout::DisplayOrientation orientation) {
    if (TryDrawAdaptedScreen(screen_info, x, y, w, h, orientation)) {
        return;
    }

    const auto vertices =
        BuildScreenRectVertices(x, y, w, h, orientation, screen_info.display_texcoords);
    if (orientation == Layout::DisplayOrientation::Portrait ||
        orientation == Layout::DisplayOrientation::PortraitFlipped) {
        std::swap(h, w);
    }

    const u32 scale_factor = GetResolutionScaleFactor();
    const auto adaptation_sampler = VideoCore::GetWindowAdaptationSampler(
        Settings::values.window_adaptation_filter.GetValue(), GetWindowAdaptationCapabilities());
    const GLuint sampler = samplers[static_cast<std::size_t>(adaptation_sampler)].handle;
    glUniform4f(uniform_i_resolution, static_cast<float>(screen_info.texture.width * scale_factor),
                static_cast<float>(screen_info.texture.height * scale_factor),
                1.0f / static_cast<float>(screen_info.texture.width * scale_factor),
                1.0f / static_cast<float>(screen_info.texture.height * scale_factor));
    glUniform4f(uniform_o_resolution, h, w, 1.0f / h, 1.0f / w);
    state.texture_units[0].texture_2d = screen_info.display_texture;
    state.texture_units[0].sampler = sampler;
    state.Apply();

    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices.data());
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    state.texture_units[0].texture_2d = 0;
    state.texture_units[0].sampler = 0;
    state.Apply();
}

/**
 * Draws a single texture to the emulator window, rotating the texture to correct for the 3DS's LCD
 * rotation.
 */
void RendererOpenGL::DrawSingleScreenStereo(const ScreenInfo& screen_info_l,
                                            const ScreenInfo& screen_info_r, float x, float y,
                                            float w, float h,
                                            Layout::DisplayOrientation orientation) {
    if (TryDrawAdaptedScreenStereo(screen_info_l, screen_info_r, x, y, w, h, orientation)) {
        return;
    }

    const auto vertices =
        BuildScreenRectVertices(x, y, w, h, orientation, screen_info_l.display_texcoords);
    if (orientation == Layout::DisplayOrientation::Portrait ||
        orientation == Layout::DisplayOrientation::PortraitFlipped) {
        std::swap(h, w);
    }

    const u32 scale_factor = GetResolutionScaleFactor();
    const auto adaptation_sampler = VideoCore::GetWindowAdaptationSampler(
        Settings::values.window_adaptation_filter.GetValue(), GetWindowAdaptationCapabilities());
    const GLuint sampler = samplers[static_cast<std::size_t>(adaptation_sampler)].handle;
    glUniform4f(uniform_i_resolution,
                static_cast<float>(screen_info_l.texture.width * scale_factor),
                static_cast<float>(screen_info_l.texture.height * scale_factor),
                1.0f / static_cast<float>(screen_info_l.texture.width * scale_factor),
                1.0f / static_cast<float>(screen_info_l.texture.height * scale_factor));
    glUniform4f(uniform_o_resolution, h, w, 1.0f / h, 1.0f / w);
    state.texture_units[0].texture_2d = screen_info_l.display_texture;
    state.texture_units[1].texture_2d = screen_info_r.display_texture;
    state.texture_units[0].sampler = sampler;
    state.texture_units[1].sampler = sampler;
    state.Apply();

    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices.data());
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    state.texture_units[0].texture_2d = 0;
    state.texture_units[1].texture_2d = 0;
    state.texture_units[0].sampler = 0;
    state.texture_units[1].sampler = 0;
    state.Apply();
}

/**
 * Draws the emulated screens to the emulator window.
 */
void RendererOpenGL::DrawScreens(const Layout::FramebufferLayout& layout, bool flipped) {
    layout_width = layout.width;
    layout_height = layout.height;
    layout_flipped = flipped;

    if (settings.bg_color_update_requested.exchange(false)) {
        // Update background color before drawing
        glClearColor(Settings::values.bg_red.GetValue(), Settings::values.bg_green.GetValue(),
                     Settings::values.bg_blue.GetValue(), 1.0f);
    }

    if (settings.shader_update_requested.exchange(false)) {
        // Update fragment shader before drawing
        shader.Release();
        // Link shaders and get variable locations
        ReloadShader(layout.render_3d_mode);
    }

    const auto& top_screen = layout.top_screen;
    const auto& bottom_screen = layout.bottom_screen;

    glViewport(0, 0, layout.width, layout.height);
    if (render_window.NeedsClearing()) {
        glClear(GL_COLOR_BUFFER_BIT);
    }

    // Set projection matrix
    std::array<GLfloat, 3 * 2> ortho_matrix =
        MakeOrthographicMatrix((float)layout.width, (float)layout.height, flipped);
    glUniformMatrix3x2fv(uniform_modelview_matrix, 1, GL_FALSE, ortho_matrix.data());

    // Bind texture in Texture Unit 0
    glUniform1i(uniform_color_texture, 0);

    const bool stereo_single_screen =
        layout.render_3d_mode == Settings::StereoRenderOption::Anaglyph ||
        layout.render_3d_mode == Settings::StereoRenderOption::Interlaced ||
        layout.render_3d_mode == Settings::StereoRenderOption::ReverseInterlaced;

    // Bind a second texture for the right eye if in Anaglyph mode
    if (stereo_single_screen) {
        glUniform1i(uniform_color_texture_r, 1);
    }

    if (Settings::values.ambient_blur.GetValue()) {
        const auto ambient_orientation = layout.is_rotated ? Layout::DisplayOrientation::Landscape
                                                           : Layout::DisplayOrientation::Portrait;
        active_ambient->Render(
            AmbientSource{.display_texture = screen_infos[0].display_texture,
                          .display_texcoords = screen_infos[0].display_texcoords},
            layout, ambient_orientation);
    }

    glUniform1i(uniform_layer, 0);
    if (!Settings::values.swap_screen.GetValue()) {
        DrawTopScreen(layout, top_screen);
        glUniform1i(uniform_layer, 0);
        ApplySecondLayerOpacity(layout.bottom_opacity);
        DrawBottomScreen(layout, bottom_screen);
    } else {
        DrawBottomScreen(layout, bottom_screen);
        glUniform1i(uniform_layer, 0);
        ApplySecondLayerOpacity(layout.top_opacity);
        DrawTopScreen(layout, top_screen);
    }

    if (layout.additional_screen_enabled) {
        const auto& additional_screen = layout.additional_screen;
        if (!layout.additional_screen_is_bottom) {
            DrawTopScreen(layout, additional_screen);
        } else {
            DrawBottomScreen(layout, additional_screen);
        }
    }
    ResetSecondLayerOpacity();
}

void RendererOpenGL::ApplySecondLayerOpacity(float opacity) {
    state.blend.src_rgb_func = GL_CONSTANT_ALPHA;
    state.blend.src_a_func = GL_CONSTANT_ALPHA;
    state.blend.dst_a_func = GL_ONE_MINUS_CONSTANT_ALPHA;
    state.blend.dst_rgb_func = GL_ONE_MINUS_CONSTANT_ALPHA;
    state.blend.color.alpha = opacity;
}

void RendererOpenGL::ResetSecondLayerOpacity() {
    state.blend.src_rgb_func = GL_ONE;
    state.blend.dst_rgb_func = GL_ZERO;
    state.blend.src_a_func = GL_ONE;
    state.blend.dst_a_func = GL_ZERO;
    state.blend.color.alpha = 0.0f;
}

void RendererOpenGL::DrawTopScreen(const Layout::FramebufferLayout& layout,
                                   const Common::Rectangle<u32>& top_screen) {
    if (!layout.top_screen_enabled) {
        return;
    }
    int leftside, rightside;
    leftside = Settings::values.swap_eyes_3d.GetValue() ? 1 : 0;
    rightside = Settings::values.swap_eyes_3d.GetValue() ? 0 : 1;

    const float top_screen_left = static_cast<float>(top_screen.left);
    const float top_screen_top = static_cast<float>(top_screen.top);
    const float top_screen_width = static_cast<float>(top_screen.GetWidth());
    const float top_screen_height = static_cast<float>(top_screen.GetHeight());

    const auto orientation = layout.is_rotated ? Layout::DisplayOrientation::Landscape
                                               : Layout::DisplayOrientation::Portrait;
    switch (layout.render_3d_mode) {
    case Settings::StereoRenderOption::Off: {
        const int eye = static_cast<int>(Settings::values.mono_render_option.GetValue());
        DrawSingleScreen(screen_infos[eye], top_screen_left, top_screen_top, top_screen_width,
                         top_screen_height, orientation);
        break;
    }
    case Settings::StereoRenderOption::SideBySide: {
        DrawSingleScreen(screen_infos[leftside], top_screen_left / 2, top_screen_top,
                         top_screen_width / 2, top_screen_height, orientation);
        glUniform1i(uniform_layer, 1);
        DrawSingleScreen(screen_infos[rightside],
                         static_cast<float>((top_screen_left / 2) + (layout.width / 2)),
                         top_screen_top, top_screen_width / 2, top_screen_height, orientation);
        break;
    }
    case Settings::StereoRenderOption::SideBySideFull: {
        DrawSingleScreen(screen_infos[leftside], top_screen_left, top_screen_top, top_screen_width,
                         top_screen_height, orientation);
        glUniform1i(uniform_layer, 1);
        DrawSingleScreen(screen_infos[rightside],
                         static_cast<float>(top_screen_left + layout.width / 2), top_screen_top,
                         top_screen_width, top_screen_height, orientation);
        break;
    }
    case Settings::StereoRenderOption::CardboardVR: {
        DrawSingleScreen(screen_infos[leftside], top_screen_left, top_screen_top, top_screen_width,
                         top_screen_height, orientation);
        glUniform1i(uniform_layer, 1);
        DrawSingleScreen(
            screen_infos[rightside],
            static_cast<float>(layout.cardboard.top_screen_right_eye + (layout.width / 2)),
            top_screen_top, top_screen_width, top_screen_height, orientation);
        break;
    }
    case Settings::StereoRenderOption::Anaglyph:
    case Settings::StereoRenderOption::Interlaced:
    case Settings::StereoRenderOption::ReverseInterlaced: {
        DrawSingleScreenStereo(screen_infos[leftside], screen_infos[rightside], top_screen_left,
                               top_screen_top, top_screen_width, top_screen_height, orientation);
        break;
    }
    }
}

void RendererOpenGL::DrawBottomScreen(const Layout::FramebufferLayout& layout,
                                      const Common::Rectangle<u32>& bottom_screen) {
    if (!layout.bottom_screen_enabled) {
        return;
    }

    const float bottom_screen_left = static_cast<float>(bottom_screen.left);
    const float bottom_screen_top = static_cast<float>(bottom_screen.top);
    const float bottom_screen_width = static_cast<float>(bottom_screen.GetWidth());
    const float bottom_screen_height = static_cast<float>(bottom_screen.GetHeight());

    const auto orientation = layout.is_rotated ? Layout::DisplayOrientation::Landscape
                                               : Layout::DisplayOrientation::Portrait;

    switch (layout.render_3d_mode) {
    case Settings::StereoRenderOption::Off: {
        DrawSingleScreen(screen_infos[2], bottom_screen_left, bottom_screen_top,
                         bottom_screen_width, bottom_screen_height, orientation);
        break;
    }
    case Settings::StereoRenderOption::SideBySide: // Bottom screen is identical on both sides
    {

        DrawSingleScreen(screen_infos[2], bottom_screen_left / 2, bottom_screen_top,
                         bottom_screen_width / 2, bottom_screen_height, orientation);
        glUniform1i(uniform_layer, 1);
        DrawSingleScreen(
            screen_infos[2], static_cast<float>((bottom_screen_left / 2) + (layout.width / 2)),
            bottom_screen_top, bottom_screen_width / 2, bottom_screen_height, orientation);

        break;
    }
    case Settings::StereoRenderOption::SideBySideFull: {
        DrawSingleScreen(screen_infos[2], bottom_screen_left, bottom_screen_top,
                         bottom_screen_width, bottom_screen_height, orientation);
        glUniform1i(uniform_layer, 1);
        DrawSingleScreen(screen_infos[2], bottom_screen_left + layout.width / 2, bottom_screen_top,
                         bottom_screen_width, bottom_screen_height, orientation);
        break;
    }
    case Settings::StereoRenderOption::CardboardVR: {
        DrawSingleScreen(screen_infos[2], bottom_screen_left, bottom_screen_top,
                         bottom_screen_width, bottom_screen_height, orientation);
        glUniform1i(uniform_layer, 1);
        DrawSingleScreen(
            screen_infos[2],
            static_cast<float>(layout.cardboard.bottom_screen_right_eye + (layout.width / 2)),
            bottom_screen_top, bottom_screen_width, bottom_screen_height, orientation);
        break;
    }
    case Settings::StereoRenderOption::Anaglyph:
    case Settings::StereoRenderOption::Interlaced:
    case Settings::StereoRenderOption::ReverseInterlaced: {
        DrawSingleScreenStereo(screen_infos[2], screen_infos[2], bottom_screen_left,
                               bottom_screen_top, bottom_screen_width, bottom_screen_height,
                               orientation);
        break;
    }
    }
}

void RendererOpenGL::TryPresent(int timeout_ms, bool is_secondary) {
    const auto& window = is_secondary ? *secondary_window : render_window;
    const auto& layout = window.GetFramebufferLayout();
    auto frame = window.mailbox->TryGetPresentFrame(timeout_ms);
    if (!frame) {
        LOG_DEBUG(Render_OpenGL, "TryGetPresentFrame returned no frame to present");
        return;
    }

    // Clearing before a full overwrite of a fbo can signal to drivers that they can avoid a
    // readback since we won't be doing any blending
    glClear(GL_COLOR_BUFFER_BIT);

    // Recreate the presentation FBO if the color attachment was changed
    if (frame->color_reloaded) {
        LOG_DEBUG(Render_OpenGL, "Reloading present frame");
        window.mailbox->ReloadPresentFrame(frame, layout.width, layout.height);
    }
    glWaitSync(frame->render_fence, 0, GL_TIMEOUT_IGNORED);
    // INTEL workaround.
    // Normally we could just delete the draw fence here, but due to driver bugs, we can just delete
    // it on the emulation thread without too much penalty
    // glDeleteSync(frame.render_sync);
    // frame.render_sync = 0;

    glBindFramebuffer(GL_READ_FRAMEBUFFER, frame->present.handle);
    glBlitFramebuffer(0, 0, frame->width, frame->height, 0, 0, layout.width, layout.height,
                      GL_COLOR_BUFFER_BIT, GL_LINEAR);

    // Delete the fence if we're re-presenting to avoid leaking fences
    if (frame->present_fence) {
        glDeleteSync(frame->present_fence);
    }

    /* insert fence for the main thread to block on */
    frame->present_fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    glFlush();

    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
}

void RendererOpenGL::PrepareVideoDumping() {
    auto* mailbox = static_cast<OGLVideoDumpingMailbox*>(frame_dumper.mailbox.get());
    {
        std::scoped_lock lock{mailbox->swap_chain_lock};
        mailbox->quit = false;
    }
    frame_dumper.StartDumping();
}

void RendererOpenGL::CleanupVideoDumping() {
    frame_dumper.StopDumping();
    auto* mailbox = static_cast<OGLVideoDumpingMailbox*>(frame_dumper.mailbox.get());
    {
        std::scoped_lock lock{mailbox->swap_chain_lock};
        mailbox->quit = true;
    }
    mailbox->free_cv.notify_one();
}

} // namespace OpenGL
