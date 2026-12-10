// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <catch2/catch_test_macros.hpp>
#include "video_core/window_adaptation_filter.h"

using Settings::WindowAdaptationFilter;
using VideoCore::WindowAdaptationSampler;
using VideoCore::WindowAdaptationStage;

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

TEST_CASE("Window adaptation resolves invalid and unavailable FSR filters",
          "[video_core][window_adaptation]") {
    constexpr auto invalid = static_cast<WindowAdaptationFilter>(0xFFFF);

    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(invalid, false) ==
            WindowAdaptationFilter::Bilinear);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Fsr1, false) ==
            WindowAdaptationFilter::Bilinear);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Fsr1, true) ==
            WindowAdaptationFilter::Fsr1);
    REQUIRE(VideoCore::ResolveWindowAdaptationFilter(WindowAdaptationFilter::Bicubic, false) ==
            WindowAdaptationFilter::Bicubic);
}

TEST_CASE("Window adaptation selects an intermediate pass only for shader filters",
          "[video_core][window_adaptation]") {
    REQUIRE_FALSE(
        VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Nearest, false));
    REQUIRE_FALSE(
        VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Bilinear, false));
    REQUIRE_FALSE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Fsr1, false));
    REQUIRE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Bicubic, false));
    REQUIRE(VideoCore::UsesWindowAdaptationShaderPass(WindowAdaptationFilter::Lanczos, false));
}
