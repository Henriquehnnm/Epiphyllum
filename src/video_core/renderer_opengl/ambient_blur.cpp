// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <algorithm>
#include <cmath>
#include "common/logging/log.h"
#include "common/math_util.h"
#include "common/settings.h"
#include "core/frontend/framebuffer_layout.h"
#include "video_core/renderer_opengl/ambient_blur.h"

#include "video_core/host_shaders/window_adaptation/ambient/ambient_vert.h"
#include "video_core/host_shaders/window_adaptation/ambient/opengl_ambient_background_frag.h"
#include "video_core/host_shaders/window_adaptation/ambient/opengl_ambient_blur_frag.h"
#include "video_core/host_shaders/window_adaptation/ambient/opengl_ambient_source_frag.h"
#include "video_core/host_shaders/window_adaptation/ambient/opengl_ambient_temporal_frag.h"

namespace OpenGL {

namespace {

void SetProgramUniform(GLuint program, GLint location, float value) {
    glProgramUniform1f(program, location, value);
}

} // Anonymous namespace

AmbientBlur::~AmbientBlur() {
    Release();
}

void AmbientBlur::Init() {
    if (initialized) {
        return;
    }

    source_program.program.SetDebugName("AMBIENT_SOURCE");
    source_program.program.Create(HostShaders::AMBIENT_VERT,
                                  HostShaders::OPENGL_AMBIENT_SOURCE_FRAG);

    blur_program.program.SetDebugName("AMBIENT_BLUR");
    blur_program.program.Create(HostShaders::AMBIENT_VERT, HostShaders::OPENGL_AMBIENT_BLUR_FRAG);

    temporal_program.program.SetDebugName("AMBIENT_TEMPORAL");
    temporal_program.program.Create(HostShaders::AMBIENT_VERT,
                                    HostShaders::OPENGL_AMBIENT_TEMPORAL_FRAG);

    background_program.program.SetDebugName("AMBIENT_BACKGROUND");
    background_program.program.Create(HostShaders::AMBIENT_VERT,
                                      HostShaders::OPENGL_AMBIENT_BACKGROUND_FRAG);

    source_program.source_texture =
        glGetUniformLocation(source_program.program.handle, "source_texture");
    source_program.source_rect = glGetUniformLocation(source_program.program.handle, "source_rect");
    source_program.source_orientation =
        glGetUniformLocation(source_program.program.handle, "source_orientation");
    source_program.crop_scale = glGetUniformLocation(source_program.program.handle, "crop_scale");
    source_program.overscan = glGetUniformLocation(source_program.program.handle, "overscan");

    blur_program.input_texture = glGetUniformLocation(blur_program.program.handle, "input_texture");
    blur_program.blur_direction =
        glGetUniformLocation(blur_program.program.handle, "blur_direction");

    temporal_program.previous_texture =
        glGetUniformLocation(temporal_program.program.handle, "previous_texture");
    temporal_program.current_texture =
        glGetUniformLocation(temporal_program.program.handle, "current_texture");
    temporal_program.temporal_weight =
        glGetUniformLocation(temporal_program.program.handle, "temporal_weight");

    background_program.ambient_texture =
        glGetUniformLocation(background_program.program.handle, "ambient_texture");
    background_program.ambient_dim =
        glGetUniformLocation(background_program.program.handle, "ambient_dim");
    background_program.ambient_saturation =
        glGetUniformLocation(background_program.program.handle, "ambient_saturation");

    glProgramUniform1i(source_program.program.handle, source_program.source_texture, 0);
    glProgramUniform1i(blur_program.program.handle, blur_program.input_texture, 0);

    glProgramUniform1i(temporal_program.program.handle, temporal_program.previous_texture, 0);
    glProgramUniform1i(temporal_program.program.handle, temporal_program.current_texture, 1);

    glProgramUniform1i(background_program.program.handle, background_program.ambient_texture, 0);
    SetProgramUniform(source_program.program.handle, source_program.overscan, 1.05f);

    linear_sampler.Create();
    glSamplerParameteri(linear_sampler.handle, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glSamplerParameteri(linear_sampler.handle, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glSamplerParameteri(linear_sampler.handle, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glSamplerParameteri(linear_sampler.handle, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    vao.Create();

    initialized = true;
}

void AmbientBlur::Release() {
    if (!initialized) {
        return;
    }

    valid = false;
    width = 0;
    height = 0;
    history_initialized = false;
    use_history_a = true;

    for (std::size_t i = 0; i < textures.size(); i++) {
        textures[i].Release();
        framebuffers[i].Release();
    }
    linear_sampler.Release();
    vao.Release();

    source_program.program.Release();
    blur_program.program.Release();
    temporal_program.program.Release();
    background_program.program.Release();

    initialized = false;
}

void AmbientBlur::Render(const AmbientSource& top_screen, const Layout::FramebufferLayout& layout,
                         Layout::DisplayOrientation orientation) {
    if (!Settings::values.ambient_blur.GetValue() || top_screen.display_texture == 0 ||
        layout.width == 0 || layout.height == 0) {
        return;
    }

    const u32 max_dimension = std::max(layout.width, layout.height);
    const u32 new_width =
        std::clamp<u32>(static_cast<u32>(std::lround(96.0f * static_cast<float>(layout.width) /
                                                     static_cast<float>(max_dimension))),
                        16u, 96u);
    const u32 new_height =
        std::clamp<u32>(static_cast<u32>(std::lround(96.0f * static_cast<float>(layout.height) /
                                                     static_cast<float>(max_dimension))),
                        16u, 96u);
    Configure(new_width, new_height);
    if (!valid) {
        return;
    }

    const bool is_landscape = orientation == Layout::DisplayOrientation::Landscape ||
                              orientation == Layout::DisplayOrientation::LandscapeFlipped;
    const float logical_width = is_landscape ? 400.0f : 240.0f;
    const float logical_height = is_landscape ? 240.0f : 400.0f;
    const float cover_scale = std::max(static_cast<float>(layout.width) / logical_width,
                                       static_cast<float>(layout.height) / logical_height);
    const float crop_scale_x = (static_cast<float>(layout.width) / logical_width) / cover_scale;
    const float crop_scale_y = (static_cast<float>(layout.height) / logical_height) / cover_scale;

    const OpenGLState prev_state = OpenGLState::GetCurState();
    OpenGLState state = prev_state;

    state.scissor.enabled = false;
    state.blend.enabled = false;
    state.depth.test_enabled = false;
    state.draw.vertex_array = vao.handle;
    state.viewport.x = 0;
    state.viewport.y = 0;
    state.viewport.width = static_cast<GLsizei>(width);
    state.viewport.height = static_cast<GLsizei>(height);
    state.Apply();

    DrawSource(top_screen, orientation, top_screen.display_texcoords, crop_scale_x, crop_scale_y,
               state);
    DrawBlurHorizontal(state);
    DrawBlurVertical(state);
    DrawTemporal(state);
    DrawBackground(state, prev_state.draw.draw_framebuffer, layout.width, layout.height);

    state = prev_state;
    state.Apply();
}

void AmbientBlur::Configure(u32 new_width, u32 new_height) {
    if (!initialized || new_width == 0 || new_height == 0) {
        valid = false;
        return;
    }

    if (valid && width == new_width && height == new_height) {
        return;
    }

    width = new_width;
    height = new_height;
    use_history_a = true;
    history_initialized = false;

    for (std::size_t i = 0; i < textures.size(); i++) {
        textures[i].Release();
        framebuffers[i].Release();
        textures[i].Create();
        framebuffers[i].Create();
        textures[i].Allocate(GL_TEXTURE_2D, 1, GL_RGBA8, static_cast<GLsizei>(width),
                             static_cast<GLsizei>(height));

        glBindFramebuffer(GL_FRAMEBUFFER, framebuffers[i].handle);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                               textures[i].handle, 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            LOG_ERROR(Render_OpenGL, "Incomplete ambient blur framebuffer {} at {}x{}", i, width,
                      height);
            valid = false;
            return;
        }
    }

    valid = true;
}

void AmbientBlur::DrawSource(const AmbientSource& top_screen,
                             Layout::DisplayOrientation orientation,
                             const Common::Rectangle<float>& texcoords, float crop_scale_x,
                             float crop_scale_y, const OpenGLState& base_state) {
    OpenGLState state = base_state;

    state.draw.draw_framebuffer = framebuffers[ToIndex(TextureTarget::Current)].handle;
    state.draw.shader_program = source_program.program.handle;
    state.texture_units[0].texture_2d = top_screen.display_texture;
    state.texture_units[0].target = GL_TEXTURE_2D;
    state.texture_units[0].sampler = linear_sampler.handle;
    state.viewport.x = 0;
    state.viewport.y = 0;
    state.viewport.width = static_cast<GLsizei>(width);
    state.viewport.height = static_cast<GLsizei>(height);
    state.Apply();

    glProgramUniform4f(source_program.program.handle, source_program.source_rect, texcoords.left,
                       texcoords.top, texcoords.right, texcoords.bottom);
    glProgramUniform1i(source_program.program.handle, source_program.source_orientation,
                       orientation == Layout::DisplayOrientation::Landscape
                           ? 0
                           : (orientation == Layout::DisplayOrientation::Portrait ? 1 : 2));
    glProgramUniform2f(source_program.program.handle, source_program.crop_scale, crop_scale_x,
                       crop_scale_y);

    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void AmbientBlur::DrawBlurHorizontal(const OpenGLState& base_state) {
    OpenGLState state = base_state;

    state.draw.draw_framebuffer = framebuffers[ToIndex(TextureTarget::Temporary)].handle;
    state.draw.shader_program = blur_program.program.handle;
    state.texture_units[0].texture_2d = textures[ToIndex(TextureTarget::Current)].handle;
    state.texture_units[0].target = GL_TEXTURE_2D;
    state.texture_units[0].sampler = linear_sampler.handle;
    state.viewport.x = 0;
    state.viewport.y = 0;
    state.viewport.width = static_cast<GLsizei>(width);
    state.viewport.height = static_cast<GLsizei>(height);
    state.Apply();

    glProgramUniform2f(blur_program.program.handle, blur_program.blur_direction,
                       1.0f / static_cast<float>(width), 0.0f);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void AmbientBlur::DrawBlurVertical(const OpenGLState& base_state) {
    OpenGLState state = base_state;

    state.draw.draw_framebuffer = framebuffers[ToIndex(TextureTarget::Current)].handle;
    state.draw.shader_program = blur_program.program.handle;
    state.texture_units[0].texture_2d = textures[ToIndex(TextureTarget::Temporary)].handle;
    state.texture_units[0].target = GL_TEXTURE_2D;
    state.texture_units[0].sampler = linear_sampler.handle;
    state.viewport.x = 0;
    state.viewport.y = 0;
    state.viewport.width = static_cast<GLsizei>(width);
    state.viewport.height = static_cast<GLsizei>(height);
    state.Apply();

    glProgramUniform2f(blur_program.program.handle, blur_program.blur_direction, 0.0f,
                       1.0f / static_cast<float>(height));
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void AmbientBlur::DrawTemporal(const OpenGLState& base_state) {
    OpenGLState state = base_state;

    const auto output = use_history_a ? TextureTarget::HistoryA : TextureTarget::HistoryB;
    const auto previous = use_history_a ? TextureTarget::HistoryB : TextureTarget::HistoryA;

    state.draw.draw_framebuffer = framebuffers[ToIndex(output)].handle;
    state.draw.shader_program = temporal_program.program.handle;
    state.texture_units[0].texture_2d = textures[ToIndex(previous)].handle;
    state.texture_units[0].target = GL_TEXTURE_2D;
    state.texture_units[0].sampler = linear_sampler.handle;
    state.texture_units[1].texture_2d = textures[ToIndex(TextureTarget::Current)].handle;
    state.texture_units[1].target = GL_TEXTURE_2D;
    state.texture_units[1].sampler = linear_sampler.handle;
    state.viewport.x = 0;
    state.viewport.y = 0;
    state.viewport.width = static_cast<GLsizei>(width);
    state.viewport.height = static_cast<GLsizei>(height);
    state.Apply();

    const float requested_weight =
        static_cast<float>(Settings::values.ambient_blur_temporal.GetValue()) / 100.0f;
    const float temporal_weight = history_initialized ? requested_weight : 0.0f;
    glProgramUniform1f(temporal_program.program.handle, temporal_program.temporal_weight,
                       temporal_weight);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    use_history_a = !use_history_a;
    history_initialized = true;
}

void AmbientBlur::DrawBackground(const OpenGLState& base_state, GLuint target_framebuffer,
                                 u32 viewport_width, u32 viewport_height) {
    const auto history = use_history_a ? TextureTarget::HistoryB : TextureTarget::HistoryA;

    OpenGLState state = base_state;

    state.draw.draw_framebuffer = target_framebuffer;
    state.draw.shader_program = background_program.program.handle;
    state.texture_units[0].texture_2d = textures[ToIndex(history)].handle;
    state.texture_units[0].target = GL_TEXTURE_2D;
    state.texture_units[0].sampler = linear_sampler.handle;
    state.viewport.x = 0;
    state.viewport.y = 0;
    state.viewport.width = static_cast<GLsizei>(viewport_width);
    state.viewport.height = static_cast<GLsizei>(viewport_height);
    state.Apply();

    glProgramUniform1f(background_program.program.handle, background_program.ambient_dim,
                       static_cast<float>(Settings::values.ambient_blur_dim.GetValue()) / 100.0f);
    glProgramUniform1f(background_program.program.handle, background_program.ambient_saturation,
                       0.75f);

    glDrawArrays(GL_TRIANGLES, 0, 3);
}

} // namespace OpenGL