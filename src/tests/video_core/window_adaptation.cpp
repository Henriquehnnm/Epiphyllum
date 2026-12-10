// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <catch2/catch_test_macros.hpp>
#include "video_core/window_adaptation_filter.h"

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
}
