// Copyright 2023-2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include <array>
#include "common/common_types.h"
#include "common/math_util.h"
#include "video_core/renderer_base.h"
#ifdef HAVE_LIBRETRO
#include "citra_libretro/libretro_vk.h"
#else
#include "video_core/renderer_vulkan/vk_instance.h"
#include "video_core/renderer_vulkan/vk_present_window.h"
#endif
#include "video_core/renderer_vulkan/vk_resource_pool.h"
#include "video_core/renderer_vulkan/vk_rasterizer.h"
#include "video_core/renderer_vulkan/vk_render_manager.h"
#include "video_core/renderer_vulkan/vk_scheduler.h"

namespace Core {
class System;
}

namespace Memory {
class MemorySystem;
}

namespace Pica {
class PicaCore;
}

namespace Layout {
struct FramebufferLayout;
enum class DisplayOrientation;
}

namespace VideoCore {
class GPU;
}

namespace Vulkan {

struct TextureInfo {
    u32 width;
    u32 height;
    Pica::PixelFormat format;
    vk::Image image;
    vk::ImageView image_view;
    VmaAllocation allocation;
};

struct ScreenInfo {
    TextureInfo texture;
    Common::Rectangle<f32> texcoords;
    vk::ImageView image_view;
};

struct PresentUniformData {
    std::array<f32, 4 * 4> modelview;
    Common::Vec4f i_resolution;
    Common::Vec4f o_resolution;
    int screen_id_l = 0;
    int screen_id_r = 0;
    int layer = 0;
    int reverse_interlaced = 0;
    // RCAS sharpness in stops; unused by the non-FSR shaders.
    f32 fsr_sharpness = 0.0f;
    // EASU source mapping: Layout::DisplayOrientation and the display texcoords
    // rectangle (left, top, right, bottom) in screen-space UV. Unused by the
    // non-FSR shaders.
    int source_orientation = 0;
    // std430 aligns a vec4 to 16 bytes, so this member must keep that offset.
    alignas(16) Common::Vec4f source_rect{};
    // Ambient background parameters: x=dim, y=saturation, z=overscan,
    // w=temporal weight. Used only by the ambient shaders.
    alignas(16) Common::Vec4f ambient_params{};
    // xy=Cover crop scale, zw=blur direction in texture UV units.
    alignas(16) Common::Vec4f ambient_source_blur{};
};
static_assert(sizeof(PresentUniformData) == 176,
              "PresentUniformData does not structure in shader!");

/// Offscreen color target used by the window adaptation shader pass.
struct AdaptationImage {
    vk::Image image;
    vk::ImageView image_view;
    VmaAllocation allocation = nullptr;
    vk::Framebuffer framebuffer;
    u32 width = 0;
    u32 height = 0;
    u32 frame = 0;
};

class RendererVulkan : public VideoCore::RendererBase {
    static constexpr std::size_t PRESENT_PIPELINES = 3;
    static constexpr std::size_t ADAPTATION_PIPELINES = 5;
    static constexpr std::size_t ADAPTATION_IMAGES = 12;
    static constexpr std::size_t AMBIENT_PIPELINES = 4;
    static constexpr std::size_t AMBIENT_IMAGES = 4;

public:
    explicit RendererVulkan(Core::System& system, Pica::PicaCore& pica, Frontend::EmuWindow& window,
                            Frontend::EmuWindow* secondary_window);
    ~RendererVulkan() override;

    [[nodiscard]] VideoCore::RasterizerInterface* Rasterizer() override {
        return &rasterizer;
    }

    void NotifySurfaceChanged(bool second) override;

    void SwapBuffers() override;
    void TryPresent(int timeout_ms, bool is_secondary) override {}

private:
    void ReloadPipeline(Settings::StereoRenderOption render_3d);
    void CompileShaders();
    void BuildLayouts();
    void BuildPipelines();
    [[nodiscard]] vk::RenderPass CreateAdaptationRenderpass() const;
    void DestroyAdaptationImage(AdaptationImage& image);
    void ReleaseAdaptationImage(AdaptationImage& image);
    void ReleaseAdaptationImages(bool wait = true);
    AdaptationImage& AcquireAdaptationImage(u32 width, u32 height);
    AdaptationImage& RenderAdaptationPass(vk::ImageView source_view,
                                          const Common::Rectangle<f32>& texcoords, u32 source_width,
                                          u32 source_height, u32 target_width, u32 target_height,
                                          Layout::DisplayOrientation orientation,
                                          u32 pipeline_index, vk::Sampler sampler, f32 sharpness);
    void RenderAdaptationImage(const ScreenInfo& screen_info, float w, float h,
                               Layout::DisplayOrientation orientation,
                               Settings::WindowAdaptationFilter filter);
    void CompileAmbientShaders();
    void BuildAmbientPipelines();
    void EnsureAmbientImage(AdaptationImage& image, u32 width, u32 height);
    void RenderAmbientPass(u32 pipeline_index, vk::ImageView source_view,
                           vk::ImageView second_view, bool use_second,
                           AdaptationImage& destination, PresentUniformData info,
                           vk::Sampler sampler);
    void RenderAmbientBackgroundPass(AdaptationImage& source,
                                     const Layout::FramebufferLayout& layout,
                                     PresentUniformData info, vk::Sampler sampler);
    void PrepareAmbientBackground(const ScreenInfo& top_screen,
                                  const Layout::FramebufferLayout& layout,
                                  Layout::DisplayOrientation orientation);
    void DrawAmbientBackground(const Layout::FramebufferLayout& layout);
    void DrawScreenLayout(const Layout::FramebufferLayout& layout);
    void ConfigureFramebufferTexture(TextureInfo& texture,
                                     const Pica::FramebufferConfig& framebuffer);
    void ConfigureRenderPipeline();
    void PrepareRendertarget();
    void LimitFramesAheadOfGpu() override;
    void RenderScreenshot();
    void RenderScreenshotWithStagingCopy();
    bool TryRenderScreenshotWithHostMemory();
    void PrepareDraw(Frame* frame, const Layout::FramebufferLayout& layout);
    void RenderToWindow(PresentWindow& window, const Layout::FramebufferLayout& layout,
                        bool flipped);

    void DrawScreens(Frame* frame, const Layout::FramebufferLayout& layout, bool flipped);
    void DrawBottomScreen(const Layout::FramebufferLayout& layout,
                          const Common::Rectangle<u32>& bottom_screen);

    void DrawTopScreen(const Layout::FramebufferLayout& layout,
                       const Common::Rectangle<u32>& top_screen);
    void DrawSingleScreen(u32 screen_id, float x, float y, float w, float h,
                          Layout::DisplayOrientation orientation);
    void DrawSingleScreenStereo(u32 screen_id_l, u32 screen_id_r, float x, float y, float w,
                                float h, Layout::DisplayOrientation orientation);

    void ApplySecondLayerOpacity(float alpha);

    void DrawCursor(const Layout::FramebufferLayout& layout);

    void LoadFBToScreenInfo(const Pica::FramebufferConfig& framebuffer, ScreenInfo& screen_info,
                            bool right_eye);
    void FillScreen(Common::Vec3<u8> color, const TextureInfo& texture);

private:
    Memory::MemorySystem& memory;
    Pica::PicaCore& pica;

#ifdef HAVE_LIBRETRO
    LibRetroVKInstance instance;
#else
    Instance instance;
#endif
    Scheduler scheduler;
    RenderManager renderpass_cache;
    PresentWindow main_present_window;
    StreamBuffer vertex_buffer;
    DescriptorUpdateQueue update_queue;
    RasterizerVulkan rasterizer;
    std::unique_ptr<PresentWindow> secondary_present_window_ptr;
    DescriptorHeap present_heap;
    DescriptorHeap adaptation_heap;
    DescriptorHeap ambient_heap;
    vk::UniquePipelineLayout present_pipeline_layout;
    vk::UniquePipelineLayout adaptation_pipeline_layout;
    vk::UniquePipelineLayout ambient_pipeline_layout;
    std::array<vk::Pipeline, PRESENT_PIPELINES> present_pipelines;
    std::array<vk::ShaderModule, PRESENT_PIPELINES> present_shaders;
    std::array<vk::Pipeline, ADAPTATION_PIPELINES> adaptation_pipelines{};
    std::array<vk::ShaderModule, ADAPTATION_PIPELINES> adaptation_shaders{};
    std::array<AdaptationImage, ADAPTATION_IMAGES> adaptation_images{};
    std::array<vk::ImageView, ADAPTATION_IMAGES> adapted_views{};
    std::array<AdaptationImage, AMBIENT_IMAGES> ambient_images{};
    std::array<vk::Pipeline, AMBIENT_PIPELINES> ambient_pipelines{};
    std::array<vk::ShaderModule, AMBIENT_PIPELINES> ambient_shaders{};
    vk::RenderPass adaptation_renderpass{};
    bool ambient_history_a = true;
    bool ambient_history_initialized = false;
    u32 adaptation_frame = 1;
    u32 adapted_view_count = 0;
    u32 adapted_view_cursor = 0;
    Settings::WindowAdaptationFilter adaptation_filter{};
    bool adaptation_mode = false;
    std::array<vk::Sampler, 2> present_samplers;
    vk::ShaderModule present_vertex_shader;
    u32 current_pipeline = 0;

    std::array<ScreenInfo, 3> screen_infos{};
    PresentUniformData draw_info{};
    vk::ClearColorValue clear_color{};

    vk::ShaderModule cursor_vertex_shader{};
    vk::ShaderModule cursor_fragment_shader{};
    vk::Pipeline cursor_pipeline{};
    vk::UniquePipelineLayout cursor_pipeline_layout{};
    bool isSecondaryWindow;
    bool secondaryWindowEnabled;
    bool screenRendered;
    u64 previous_game_frame_tick{};
};

} // namespace Vulkan
