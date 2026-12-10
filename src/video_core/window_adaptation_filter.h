// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include <array>
#include <string_view>
#include <utility>
#include "common/settings.h"
#include "core/frontend/framebuffer_layout.h"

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
    {Settings::WindowAdaptationFilter::Fsr1, WindowAdaptationStage::ShaderPass,
     WindowAdaptationSampler::Nearest, "fsr1"},
}};

/// Backend capabilities used to resolve a requested filter to an executable one.
struct WindowAdaptationCapabilities {
    /// The backend can run the Bicubic/Lanczos intermediate shader pass.
    bool shader_pass{};
    /// The backend can run the AMD FSR 1 passes.
    bool fsr1{};
};

/**
 * Returns the source dimensions in the orientation presented on screen.
 * 3DS framebuffers are stored rotated 90 degrees: landscape layouts sample the
 * texture with swapped axes, so FSR applicability and the EASU logical input
 * size must use these dimensions instead of the raw texture size.
 */
constexpr std::pair<u32, u32> GetWindowAdaptationLogicalSourceSize(
    Layout::DisplayOrientation orientation, u32 source_width, u32 source_height) {
    switch (orientation) {
    case Layout::DisplayOrientation::Landscape:
    case Layout::DisplayOrientation::LandscapeFlipped:
        return {source_height, source_width};
    case Layout::DisplayOrientation::Portrait:
    case Layout::DisplayOrientation::PortraitFlipped:
        return {source_width, source_height};
    }
    return {source_width, source_height};
}

/// FSR 1 upscales spatial content up to 4x per axis. Smaller or equal targets
/// and larger scale factors use the backend's Bilinear fallback.
constexpr bool IsWindowAdaptationFsrApplicable(u32 source_width, u32 source_height,
                                               u32 target_width, u32 target_height) {
    if (source_width == 0 || source_height == 0 || target_width == 0 || target_height == 0) {
        return false;
    }
    if (target_width <= source_width || target_height <= source_height) {
        return false;
    }
    return target_width <= source_width * 4 && target_height <= source_height * 4;
}

/**
 * Resolves a requested filter to one the current backend can execute.
 * Invalid values and filters whose backend integration is unavailable fall
 * back to Bilinear.
 */
constexpr Settings::WindowAdaptationFilter ResolveWindowAdaptationFilter(
    Settings::WindowAdaptationFilter requested, WindowAdaptationCapabilities capabilities) {
    if (!Settings::IsValidWindowAdaptationFilter(requested)) {
        return Settings::WindowAdaptationFilter::Bilinear;
    }
    switch (requested) {
    case Settings::WindowAdaptationFilter::Bicubic:
    case Settings::WindowAdaptationFilter::Lanczos:
        return capabilities.shader_pass ? requested : Settings::WindowAdaptationFilter::Bilinear;
    case Settings::WindowAdaptationFilter::Fsr1:
        return capabilities.fsr1 ? requested : Settings::WindowAdaptationFilter::Bilinear;
    default:
        return requested;
    }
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
                                              WindowAdaptationCapabilities capabilities) {
    const auto resolved = ResolveWindowAdaptationFilter(filter, capabilities);
    return GetWindowAdaptationFilterInfo(resolved).stage == WindowAdaptationStage::ShaderPass;
}

/// Returns the sampler the final composition must use for an executable filter.
constexpr WindowAdaptationSampler GetWindowAdaptationSampler(
    Settings::WindowAdaptationFilter filter, WindowAdaptationCapabilities capabilities) {
    const auto resolved = ResolveWindowAdaptationFilter(filter, capabilities);
    return GetWindowAdaptationFilterInfo(resolved).sampler;
}

} // namespace VideoCore
