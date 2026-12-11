// Copyright 2014-2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include <array>
#include "video_core/renderer_base.h"
#include "video_core/renderer_opengl/ambient_blur.h"
#include "video_core/renderer_opengl/frame_dumper_opengl.h"
#include "video_core/renderer_opengl/gl_driver.h"
#include "video_core/renderer_opengl/gl_rasterizer.h"
#include "video_core/renderer_opengl/gl_resource_manager.h"
#include "video_core/renderer_opengl/gl_state.h"
#include "video_core/window_adaptation_filter.h"

namespace Layout {
struct FramebufferLayout;
}

namespace Core {
class System;
}

namespace Settings {
enum class WindowAdaptationFilter : u32;
}

namespace OpenGL {

/// Structure used for storing information about the textures for each 3DS screen
struct TextureInfo {
    OGLTexture resource;
    u32 width;
    u32 height;
    Pica::PixelFormat format;
    GLenum gl_format;
    GLenum gl_type;
};

/// Structure used for storing information about the display target for each 3DS screen
struct ScreenInfo {
    GLuint display_texture;
    Common::Rectangle<float> display_texcoords;
    TextureInfo texture;
};

/// Intermediate color target used by the window adaptation shader pass.
struct AdaptationTarget {
    OGLTexture texture;
    OGLFramebuffer framebuffer;
    u32 width = 0;
    u32 height = 0;

    /// Allocates storage for the requested size, reusing it while the size is unchanged.
    void EnsureSize(u32 new_width, u32 new_height);

    void Release();
};

/// Small LRU cache so alternating window sizes do not reallocate every frame.
struct AdaptationTargetCache {
    static constexpr std::size_t MAX_TARGETS = 2;

    std::array<AdaptationTarget, MAX_TARGETS> targets;
    std::array<u64, MAX_TARGETS> last_used{};
    u64 clock = 0;

    AdaptationTarget& Get(u32 width, u32 height);
    void Release();
};

class RendererOpenGL : public VideoCore::RendererBase {
public:
    explicit RendererOpenGL(Core::System& system, Pica::PicaCore& pica, Frontend::EmuWindow& window,
                            Frontend::EmuWindow* secondary_window);
    ~RendererOpenGL() override;

    [[nodiscard]] VideoCore::RasterizerInterface* Rasterizer() override {
        return &rasterizer;
    }

    void SwapBuffers() override;
    void TryPresent(int timeout_ms, bool is_secondary) override;
    void PrepareVideoDumping() override;
    void CleanupVideoDumping() override;

private:
    /**
     * Reports the adaptation filters this device can execute. When the
     * adaptation shaders failed to link, every shader filter resolves to
     * Bilinear instead of drawing with a broken program.
     */
    VideoCore::WindowAdaptationCapabilities GetWindowAdaptationCapabilities() const {
        return {
            .shader_pass = shader_pass_supported,
            .fsr1 = shader_pass_supported,
        };
    }

    void InitOpenGLObjects();
    void ReloadShader(Settings::StereoRenderOption render_3d);
    void PrepareRendertarget();
    void LimitFramesAheadOfGpu() override;
    void RenderScreenshot();
    void RenderToMailbox(const Layout::FramebufferLayout& layout,
                         std::unique_ptr<Frontend::TextureMailbox>& mailbox, bool flipped);
    void ConfigureFramebufferTexture(TextureInfo& texture,
                                     const Pica::FramebufferConfig& framebuffer,
                                     const Pica::ColorFill& color_fill);
    void DrawScreens(const Layout::FramebufferLayout& layout, bool flipped);
    void ApplySecondLayerOpacity(float opacity = 1.0f);
    void ResetSecondLayerOpacity();
    void DrawBottomScreen(const Layout::FramebufferLayout& layout,
                          const Common::Rectangle<u32>& bottom_screen);
    void DrawTopScreen(const Layout::FramebufferLayout& layout,
                       const Common::Rectangle<u32>& top_screen);
    void DrawSingleScreen(const ScreenInfo& screen_info, float x, float y, float w, float h,
                          Layout::DisplayOrientation orientation);
    void DrawSingleScreenStereo(const ScreenInfo& screen_info_l, const ScreenInfo& screen_info_r,
                                float x, float y, float w, float h,
                                Layout::DisplayOrientation orientation);
    void RenderAdaptationPass(AdaptationTarget& target, const ScreenInfo& screen_info, float w,
                              float h, Layout::DisplayOrientation orientation,
                              Settings::WindowAdaptationFilter filter);
    void RenderAdaptationDraw(AdaptationTarget& target, GLuint source_texture,
                              const Common::Rectangle<float>& texcoords, u32 source_width,
                              u32 source_height, float w, float h,
                              Layout::DisplayOrientation orientation, std::size_t program_index,
                              GLuint sampler, float sharpness);
    GLuint RenderFsrScreen(const ScreenInfo& screen_info, float w, float h,
                           Layout::DisplayOrientation orientation, AdaptationTarget& easu_target,
                           AdaptationTarget& rcas_target);
    void DrawAdaptedTexture(GLuint texture, float x, float y, float w, float h);
    void RestoreWindowState();
    bool TryDrawAdaptedScreen(const ScreenInfo& screen_info, float x, float y, float w, float h,
                              Layout::DisplayOrientation orientation);
    bool TryDrawAdaptedScreenStereo(const ScreenInfo& screen_info_l,
                                    const ScreenInfo& screen_info_r, float x, float y, float w,
                                    float h, Layout::DisplayOrientation orientation);

    // Loads framebuffer from emulated memory into the display information structure
    void LoadFBToScreenInfo(const Pica::FramebufferConfig& framebuffer, ScreenInfo& screen_info,
                            bool right_eye, const Pica::ColorFill& color_fill);

private:
    Pica::PicaCore& pica;
    Driver driver;
    RasterizerOpenGL rasterizer;
    OpenGLState state;

    // OpenGL object IDs
    OGLVertexArray vertex_array;
    OGLBuffer vertex_buffer;
    OGLProgram shader;
    std::array<OGLProgram, 5> adaptation_programs;
    OGLFramebuffer screenshot_framebuffer;
    std::array<OGLSampler, 2> samplers;
    std::array<AdaptationTargetCache, 4> adaptation_targets;

    // Ambient background pipelines: the main window, a secondary window and
    // video dumping keep independent history, so one does not advance or resize
    // the ambient state of another.
    AmbientBlur main_ambient;
    AmbientBlur secondary_ambient;
    AmbientBlur dump_ambient;
    AmbientBlur* active_ambient = &main_ambient;

    // Display information for top and bottom screens respectively
    std::array<ScreenInfo, 3> screen_infos;

    // Shader uniform location indices
    GLuint uniform_modelview_matrix;
    GLuint uniform_color_texture;
    GLuint uniform_color_texture_r;

    // Shader uniform for Dolphin compatibility
    GLuint uniform_i_resolution;
    GLuint uniform_o_resolution;
    GLuint uniform_layer;

    // Window adaptation pass uniforms, indexed like adaptation_programs.
    std::array<GLuint, 5> adaptation_modelview_matrix{};
    std::array<GLuint, 5> adaptation_i_resolution{};
    std::array<GLuint, 5> adaptation_o_resolution{};
    GLuint adaptation_fsr_sharpness{};
    // EASU-only uniforms mapping screen-aligned sampling into the rotated
    // 3DS source texture.
    GLuint adaptation_source_rect{};
    GLuint adaptation_source_orientation{};

    // Whether the window adaptation shader programs linked on this device.
    bool shader_pass_supported = true;

    // Window state captured at the start of DrawScreens, restored after adaptation passes.
    u32 layout_width = 0;
    u32 layout_height = 0;
    bool layout_flipped = false;

    // Shader attribute input indices
    GLuint attrib_position;
    GLuint attrib_tex_coord;

    FrameDumperOpenGL frame_dumper;
    GLsync previous_game_frame_fence{};
};

} // namespace OpenGL
