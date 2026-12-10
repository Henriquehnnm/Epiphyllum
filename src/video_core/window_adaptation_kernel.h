// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include <array>
#include <cmath>
#include "common/common_types.h"

namespace VideoCore {

/// Resampling kernel used by the Bicubic and Lanczos window adaptation shaders.
enum class WindowAdaptationKernel : u32 {
    /// Catmull-Rom cubic convolution (a = -0.5), support 2.
    Bicubic,
    /// Lanczos windowed sinc with a = 3, support 3.
    Lanczos3,
};

/// Kernel support radius in texels. The number of taps per axis is twice this value.
constexpr int GetWindowAdaptationKernelRadius(WindowAdaptationKernel kernel) {
    return kernel == WindowAdaptationKernel::Bicubic ? 2 : 3;
}

/// Number of taps per axis used by the kernel.
constexpr int GetWindowAdaptationKernelTaps(WindowAdaptationKernel kernel) {
    return GetWindowAdaptationKernelRadius(kernel) * 2;
}

/// Evaluates the unnormalized kernel at a distance of `x` texels.
inline float WindowAdaptationKernelWeight(WindowAdaptationKernel kernel, float x) {
    x = std::fabs(x);

    if (kernel == WindowAdaptationKernel::Bicubic) {
        if (x < 1.0f) {
            return (1.5f * x - 2.5f) * x * x + 1.0f;
        }
        if (x < 2.0f) {
            return ((-0.5f * x + 2.5f) * x - 4.0f) * x + 2.0f;
        }
        return 0.0f;
    }

    if (x >= 3.0f) {
        return 0.0f;
    }
    const auto sinc = [](float v) {
        if (std::fabs(v) < 1e-6f) {
            return 1.0f;
        }
        constexpr float pi = 3.14159265358979323846f;
        const float pv = pi * v;
        return std::sin(pv) / pv;
    };
    return sinc(x) * sinc(x / 3.0f);
}

/**
 * Computes the normalized weights of `N` taps for one axis.
 *
 * Tap `i` samples the texel at `floor(position) + i - radius + 1`, where `position`
 * is the continuous source coordinate and `fraction` is its fractional part.
 */
template <int N>
std::array<float, N> ComputeWindowAdaptationWeights(WindowAdaptationKernel kernel, float fraction) {
    std::array<float, N> weights{};
    const int radius = GetWindowAdaptationKernelRadius(kernel);

    float total = 0.0f;
    for (int i = 0; i < N; ++i) {
        const int tap = i - radius + 1;
        weights[i] = WindowAdaptationKernelWeight(kernel, static_cast<float>(tap) - fraction);
        total += weights[i];
    }

    if (total != 0.0f) {
        for (float& weight : weights) {
            weight /= total;
        }
    }
    return weights;
}

/// Clamps a tap index to the valid range of a texture with `size` texels.
constexpr int ClampWindowAdaptationTap(int tap, int size) {
    if (tap < 0) {
        return 0;
    }
    if (tap >= size) {
        return size - 1;
    }
    return tap;
}

} // namespace VideoCore
