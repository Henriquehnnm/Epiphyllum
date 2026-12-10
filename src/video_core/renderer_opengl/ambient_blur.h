// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include <array>
#include "common/common_types.h"
#include "common/math_util.h"
#include "video_core/renderer_opengl/gl_resource_manager.h"
#include "video_core/renderer_opengl/gl_state.h"

namespace Layout {
struct FramebufferLayout;
enum class DisplayOrientation;
} // namespace Layout

namespace OpenGL {

/// Minimal screen description required by the ambient background pipeline.
struct AmbientSource {
    GLuint display_texture = 0;
    Common::Rectangle<float> display_texcoords;
};

/// Ambient background pipeline drawn behind the emulated screens.
/**
 * The pipeline has four low-resolution steps:
 * - sample only the top screen into the current target with a Cover crop;
 * - separable horizontal blur;
 * - separable vertical blur;
 * - blend with the previous frame's history;
 * - final background pass applies dim, desaturation and full-screen drawing.
 */
class AmbientBlur {
public:
    AmbientBlur() = default;
    ~AmbientBlur();

    AmbientBlur(const AmbientBlur&) = delete;
    AmbientBlur& operator=(const AmbientBlur&) = delete;

    void Init();
    void Release();

    /// Draws the ambient background into the currently bound draw framebuffer.
    void Render(const AmbientSource& top_screen, const Layout::FramebufferLayout& layout,
                Layout::DisplayOrientation orientation);

private:
    enum class TextureTarget : u32 {
        Current = 0,
        Temporary = 1,
        HistoryA = 2,
        HistoryB = 3,
        Count = 4,
    };

    struct Program {
        OGLProgram program;
        GLuint source_texture = 0;
        GLuint source_rect = 0;
        GLuint source_orientation = 0;
        GLuint crop_scale = 0;
        GLuint overscan = 0;
        GLuint input_texture = 0;
        GLuint previous_texture = 0;
        GLuint current_texture = 0;
        GLuint blur_direction = 0;
        GLuint temporal_weight = 0;
        GLuint ambient_texture = 0;
        GLuint ambient_dim = 0;
        GLuint ambient_saturation = 0;
    };

    constexpr std::size_t ToIndex(TextureTarget target) const {
        return static_cast<std::size_t>(target);
    }

    void Configure(u32 width, u32 height);

    void DrawSource(const AmbientSource& top_screen, Layout::DisplayOrientation orientation,
                    const Common::Rectangle<float>& texcoords, float crop_scale_x,
                    float crop_scale_y, const OpenGLState& state);
    void DrawBlurHorizontal(const OpenGLState& state);
    void DrawBlurVertical(const OpenGLState& state);
    void DrawTemporal(const OpenGLState& state);
    void DrawBackground(const OpenGLState& state, GLuint target_framebuffer, u32 viewport_width,
                        u32 viewport_height);

    std::array<OGLTexture, static_cast<std::size_t>(TextureTarget::Count)> textures;
    std::array<OGLFramebuffer, static_cast<std::size_t>(TextureTarget::Count)> framebuffers;
    OGLSampler linear_sampler;
    OGLVertexArray vao;

    Program source_program;
    Program blur_program;
    Program temporal_program;
    Program background_program;

    bool initialized = false;
    bool valid = false;
    bool use_history_a = true;
    bool history_initialized = false;
    u32 width = 0;
    u32 height = 0;
};

} // namespace OpenGL