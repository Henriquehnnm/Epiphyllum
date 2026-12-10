// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include <array>
#include <string_view>
#include "common/settings.h"

namespace VideoCore {

/// How the selected window adaptation filter is applied to the composed image.
enum class WindowAdaptationStage : u32 {
    /// Sample the emulated screen directly with the selected sampler.
    DirectSampler,
    /// Adapt the screen into an intermediate texture with a fragment shader pass.
    ShaderPass,
};

/// Sampler used by the final composition when no intermediate shader pass is required.
enum class WindowAdaptationSampler : u32 {
    Nearest = 0,
    Linear = 1,
};

struct WindowAdaptationFilterInfo {
    Settings::WindowAdaptationFilter filter;
    WindowAdaptationStage stage;
    WindowAdaptationSampler sampler;
    std::string_view shader_name;
};

inline constexpr std::array<WindowAdaptationFilterInfo, 5> WINDOW_ADAPTATION_FILTERS{{
    {Settings::WindowAdaptationFilter::Nearest,
     WindowAdaptationStage::DirectSampler,
     WindowAdaptationSampler::Nearest,
     {}},
    {Settings::WindowAdaptationFilter::Bilinear,
     WindowAdaptationStage::DirectSampler,
     WindowAdaptationSampler::Linear,
     {}},
    {Settings::WindowAdaptationFilter::Bicubic, WindowAdaptationStage::ShaderPass,
     WindowAdaptationSampler::Nearest, "bicubic"},
    {Settings::WindowAdaptationFilter::Lanczos, WindowAdaptationStage::ShaderPass,
     WindowAdaptationSampler::Nearest, "lanczos3"},
    {Settings::WindowAdaptationFilter::Fsr1,
     WindowAdaptationStage::DirectSampler,
     WindowAdaptationSampler::Linear,
     {}},
}};

/**
 * Resolves a requested filter to one that the current build can execute.
 * Invalid values and FSR1 (until its backend integration exists) fall back to Bilinear.
 */
constexpr Settings::WindowAdaptationFilter ResolveWindowAdaptationFilter(
    Settings::WindowAdaptationFilter requested, bool fsr1_available) {
    if (!Settings::IsValidWindowAdaptationFilter(requested)) {
        return Settings::WindowAdaptationFilter::Bilinear;
    }
    if (requested == Settings::WindowAdaptationFilter::Fsr1 && !fsr1_available) {
        return Settings::WindowAdaptationFilter::Bilinear;
    }
    return requested;
}

/// Returns the static description for a filter. Invalid values resolve to Bilinear.
constexpr const WindowAdaptationFilterInfo& GetWindowAdaptationFilterInfo(
    Settings::WindowAdaptationFilter filter) {
    const auto resolved = Settings::SanitizeWindowAdaptationFilter(filter);
    for (const auto& info : WINDOW_ADAPTATION_FILTERS) {
        if (info.filter == resolved) {
            return info;
        }
    }
    return WINDOW_ADAPTATION_FILTERS[1];
}

constexpr bool UsesWindowAdaptationShaderPass(Settings::WindowAdaptationFilter filter,
                                              bool fsr1_available) {
    const auto resolved = ResolveWindowAdaptationFilter(filter, fsr1_available);
    return GetWindowAdaptationFilterInfo(resolved).stage == WindowAdaptationStage::ShaderPass;
}

} // namespace VideoCore
