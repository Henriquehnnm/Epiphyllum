// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <cmath>
#include <cstddef>
#include <catch2/catch_test_macros.hpp>
#include "video_core/window_adaptation_filter.h"
#include "video_core/window_adaptation_kernel.h"

using Settings::WindowAdaptationFilter;
using VideoCore::WindowAdaptationCapabilities;
using VideoCore::WindowAdaptationSampler;
using VideoCore::WindowAdaptationStage;

namespace {
constexpr WindowAdaptationCapabilities no_capabilities{};
constexpr WindowAdaptationCapabilities shader_pass_only{.shader_pass = true};
constexpr WindowAdaptationCapabilities fsr1_only{.fsr1 = true};
} // namespace

TEST_CASE("Window adaptation filters have a stable direct or pass classification",
          "[video_core][window_adaptation]") {
    const auto nearest = VideoCore::GetWindowAdaptationFilterInfo(WindowAdaptationFilter::Nearest);
    REQUIRE(nearest.stage == WindowAdaptationStage::DirectSampler);
    REQUIRE(nearest.sampler == WindowAdaptationSampler::Nearest);

    const auto bilinear =
        VideoCore::GetWindowAdaptationFilterInfo(WindowAdaptationFilter::Bilinear);
    REQUIRE(bilinear.stage == WindowAdaptationStage::DirectSampler);
    REQUIRE(bilinear.sampler == WindowAdaptationSampler::Linear);

    for (const auto filter : {WindowAdaptationFilter::Bicubic, WindowAdaptationFilter::Lanczos}) {
        const auto info = VideoCore::GetWindowAdaptationFilterInfo(filter);
        REQUIRE(info.stage == WindowAdaptationStage::ShaderPass);
        REQUIRE(info.sampler == WindowAdaptationSampler::Nearest);
        REQUIRE_FALSE(info.shader_name.empty());
    }

    const auto fsr1 = VideoCore::GetWindowAdaptationFilterInfo(WindowAdaptationFilter::Fsr1);
    REQUIRE(fsr1.stage == WindowAdaptationStage::ShaderPass);
    REQUIRE(fsr1.sampler == WindowAdaptationSampler::Nearest);
    REQUIRE(fsr1.shader_name == "fsr1");
}

TEST_CASE("Window adaptation resolves invalid and unavailable filters",
          "[video_core][window_adaptation]") {
    constexpr auto invalid = static_cast<WindowAdaptationFilter>(0xFFFF);

    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(invalid, no_capabilities) ==
            WindowAdaptationFilter::Bilinear);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(
                WindowAdaptationFilter::Fsr1, no_capabilities) == WindowAdaptationFilter::Bilinear);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Fsr1, fsr1_only) ==
            WindowAdaptationFilter::Fsr1);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Bicubic,
                                                     no_capabilities) ==
            WindowAdaptationFilter::Bilinear);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Bicubic,
                                                     shader_pass_only) ==
            WindowAdaptationFilter::Bicubic);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Lanczos,
                                                     shader_pass_only) ==
            WindowAdaptationFilter::Lanczos);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Nearest,
                                                     no_capabilities) ==
            WindowAdaptationFilter::Nearest);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Bilinear,
                                                     no_capabilities) ==
            WindowAdaptationFilter::Bilinear);
}

TEST_CASE("Window adaptation selects an intermediate pass only for shader filters",
          "[video_core][window_adaptation]") {
    REQUIRE_FALSE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Nearest,
                                                            no_capabilities));
    REQUIRE_FALSE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Bilinear,
                                                            no_capabilities));
    REQUIRE_FALSE(
        VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Fsr1, no_capabilities));
    REQUIRE_FALSE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Bicubic,
                                                            no_capabilities));
    REQUIRE_FALSE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Lanczos,
                                                            no_capabilities));
    REQUIRE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Bicubic,
                                                      shader_pass_only));
    REQUIRE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Lanczos,
                                                      shader_pass_only));
    REQUIRE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Fsr1, fsr1_only));
}

TEST_CASE("Window adaptation selects the sampler for executable filters",
          "[video_core][window_adaptation]") {
    REQUIRE(
        VideoCore::GetWindowAdaptationSampler(WindowAdaptationFilter::Nearest, no_capabilities) ==
        WindowAdaptationSampler::Nearest);
    REQUIRE(
        VideoCore::GetWindowAdaptationSampler(WindowAdaptationFilter::Bilinear, no_capabilities) ==
        WindowAdaptationSampler::Linear);

    // Filters whose backend integration is unavailable fall back to linear.
    for (const auto filter : {WindowAdaptationFilter::Bicubic, WindowAdaptationFilter::Lanczos,
                              WindowAdaptationFilter::Fsr1}) {
        REQUIRE(VideoCore::GetWindowAdaptationSampler(filter, no_capabilities) ==
                WindowAdaptationSampler::Linear);
    }

    // The intermediate shader pass is sampled 1:1 in the final composition.
    for (const auto filter : {WindowAdaptationFilter::Bicubic, WindowAdaptationFilter::Lanczos}) {
        REQUIRE(VideoCore::GetWindowAdaptationSampler(filter, shader_pass_only) ==
                WindowAdaptationSampler::Nearest);
    }
    REQUIRE(VideoCore::GetWindowAdaptationSampler(WindowAdaptationFilter::Fsr1, fsr1_only) ==
            WindowAdaptationSampler::Nearest);
}

TEST_CASE("Window adaptation only upscales with FSR 1 inside its supported range",
          "[video_core][window_adaptation]") {
    using VideoCore::IsWindowAdaptationFsrApplicable;

    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(0, 240, 800, 480));
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(400, 0, 800, 480));
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(400, 240, 0, 480));
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(400, 240, 800, 0));

    // Equal or smaller targets are downscale/1:1 cases and use Bilinear.
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(400, 240, 400, 240));
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(800, 480, 400, 240));
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(400, 240, 900, 240));

    REQUIRE(IsWindowAdaptationFsrApplicable(400, 240, 401, 241));
    REQUIRE(IsWindowAdaptationFsrApplicable(400, 240, 800, 480));
    REQUIRE(IsWindowAdaptationFsrApplicable(400, 240, 1600, 960));

    // Beyond 4x per axis the backend falls back to Bilinear.
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(400, 240, 1601, 960));
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(400, 240, 1600, 961));
}

TEST_CASE("Window adaptation FSR applicability uses logical screen-aligned source size",
          "[video_core][window_adaptation]") {
    using Layout::DisplayOrientation;
    using VideoCore::GetWindowAdaptationLogicalSourceSize;
    using VideoCore::IsWindowAdaptationFsrApplicable;

    // 3DS framebuffers are stored rotated: landscape layouts sample the texture
    // with swapped axes, so the logical source size swaps the axes too.
    const auto landscape =
        GetWindowAdaptationLogicalSourceSize(DisplayOrientation::Landscape, 240, 400);
    REQUIRE(landscape.first == 400);
    REQUIRE(landscape.second == 240);

    const auto landscape_flipped =
        GetWindowAdaptationLogicalSourceSize(DisplayOrientation::LandscapeFlipped, 240, 400);
    REQUIRE(landscape_flipped.first == 400);
    REQUIRE(landscape_flipped.second == 240);

    const auto portrait =
        GetWindowAdaptationLogicalSourceSize(DisplayOrientation::Portrait, 240, 400);
    REQUIRE(portrait.first == 240);
    REQUIRE(portrait.second == 400);

    const auto portrait_flipped =
        GetWindowAdaptationLogicalSourceSize(DisplayOrientation::PortraitFlipped, 240, 400);
    REQUIRE(portrait_flipped.first == 240);
    REQUIRE(portrait_flipped.second == 400);

    // A landscape 2x window (800x480) is a 2x upscale of the logical source,
    // never the 3.33x/1.2x the raw texture dimensions alone would suggest.
    REQUIRE(IsWindowAdaptationFsrApplicable(landscape.first, landscape.second, 800, 480));
    REQUIRE(IsWindowAdaptationFsrApplicable(landscape.first, landscape.second, 1600, 960));
    REQUIRE_FALSE(IsWindowAdaptationFsrApplicable(landscape.first, landscape.second, 1601, 960));
}

TEST_CASE("Window adaptation kernels expose the expected support",
          "[video_core][window_adaptation]") {
    using VideoCore::GetWindowAdaptationKernelRadius;
    using VideoCore::GetWindowAdaptationKernelTaps;
    using VideoCore::WindowAdaptationKernel;
    using VideoCore::WindowAdaptationKernelWeight;

    REQUIRE(GetWindowAdaptationKernelRadius(WindowAdaptationKernel::Bicubic) == 2);
    REQUIRE(GetWindowAdaptationKernelRadius(WindowAdaptationKernel::Lanczos3) == 3);
    REQUIRE(GetWindowAdaptationKernelTaps(WindowAdaptationKernel::Bicubic) == 4);
    REQUIRE(GetWindowAdaptationKernelTaps(WindowAdaptationKernel::Lanczos3) == 6);

    for (const auto kernel : {WindowAdaptationKernel::Bicubic, WindowAdaptationKernel::Lanczos3}) {
        REQUIRE(WindowAdaptationKernelWeight(kernel, 0.0f) == 1.0f);
    }

    REQUIRE(WindowAdaptationKernelWeight(WindowAdaptationKernel::Bicubic, 1.0f) == 0.0f);
    REQUIRE(WindowAdaptationKernelWeight(WindowAdaptationKernel::Bicubic, 2.0f) == 0.0f);
    REQUIRE(WindowAdaptationKernelWeight(WindowAdaptationKernel::Bicubic, 2.5f) == 0.0f);
    REQUIRE(WindowAdaptationKernelWeight(WindowAdaptationKernel::Lanczos3, 3.0f) == 0.0f);
    REQUIRE(WindowAdaptationKernelWeight(WindowAdaptationKernel::Lanczos3, 4.0f) == 0.0f);
}

TEST_CASE("Window adaptation kernels produce normalized symmetric weights",
          "[video_core][window_adaptation]") {
    using VideoCore::ComputeWindowAdaptationWeights;
    using VideoCore::WindowAdaptationKernel;

    for (const float fraction : {0.0f, 0.25f, 0.5f, 0.75f, 0.999f}) {
        const auto bicubic =
            ComputeWindowAdaptationWeights<4>(WindowAdaptationKernel::Bicubic, fraction);
        float bicubic_total = 0.0f;
        for (const float weight : bicubic) {
            bicubic_total += weight;
        }
        REQUIRE(std::abs(bicubic_total - 1.0f) < 1e-5f);

        const auto lanczos =
            ComputeWindowAdaptationWeights<6>(WindowAdaptationKernel::Lanczos3, fraction);
        float lanczos_total = 0.0f;
        for (const float weight : lanczos) {
            lanczos_total += weight;
        }
        REQUIRE(std::abs(lanczos_total - 1.0f) < 1e-5f);

        const auto bicubic_mirror =
            ComputeWindowAdaptationWeights<4>(WindowAdaptationKernel::Bicubic, 1.0f - fraction);
        const auto lanczos_mirror =
            ComputeWindowAdaptationWeights<6>(WindowAdaptationKernel::Lanczos3, 1.0f - fraction);
        for (std::size_t i = 0; i < bicubic.size(); ++i) {
            REQUIRE(std::abs(bicubic[i] - bicubic_mirror[bicubic.size() - 1 - i]) < 1e-5f);
        }
        for (std::size_t i = 0; i < lanczos.size(); ++i) {
            REQUIRE(std::abs(lanczos[i] - lanczos_mirror[lanczos.size() - 1 - i]) < 1e-5f);
        }
    }
}

TEST_CASE("Window adaptation kernels reduce to identity at integer positions",
          "[video_core][window_adaptation]") {
    using VideoCore::ComputeWindowAdaptationWeights;
    using VideoCore::WindowAdaptationKernel;

    const auto bicubic = ComputeWindowAdaptationWeights<4>(WindowAdaptationKernel::Bicubic, 0.0f);
    REQUIRE(std::abs(bicubic[1] - 1.0f) < 1e-5f);
    for (std::size_t i = 0; i < bicubic.size(); ++i) {
        if (i != 1) {
            REQUIRE(std::abs(bicubic[i]) < 1e-5f);
        }
    }

    const auto lanczos = ComputeWindowAdaptationWeights<6>(WindowAdaptationKernel::Lanczos3, 0.0f);
    REQUIRE(std::abs(lanczos[2] - 1.0f) < 1e-5f);
    for (std::size_t i = 0; i < lanczos.size(); ++i) {
        if (i != 2) {
            REQUIRE(std::abs(lanczos[i]) < 1e-5f);
        }
    }
}

TEST_CASE("Window adaptation taps clamp at texture edges", "[video_core][window_adaptation]") {
    using VideoCore::ClampWindowAdaptationTap;

    REQUIRE(ClampWindowAdaptationTap(-2, 4) == 0);
    REQUIRE(ClampWindowAdaptationTap(-1, 4) == 0);
    REQUIRE(ClampWindowAdaptationTap(0, 4) == 0);
    REQUIRE(ClampWindowAdaptationTap(3, 4) == 3);
    REQUIRE(ClampWindowAdaptationTap(4, 4) == 3);
    REQUIRE(ClampWindowAdaptationTap(5, 4) == 3);
    REQUIRE(ClampWindowAdaptationTap(0, 1) == 0);
    REQUIRE(ClampWindowAdaptationTap(7, 1) == 0);
}
