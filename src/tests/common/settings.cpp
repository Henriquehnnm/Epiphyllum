// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <catch2/catch_test_macros.hpp>
#include "common/settings.h"

TEST_CASE("WindowAdaptationFilter has stable persisted values", "[common][settings]") {
    using Settings::WindowAdaptationFilter;

    STATIC_REQUIRE(static_cast<u32>(WindowAdaptationFilter::Nearest) == 0);
    STATIC_REQUIRE(static_cast<u32>(WindowAdaptationFilter::Bilinear) == 1);
    STATIC_REQUIRE(static_cast<u32>(WindowAdaptationFilter::Bicubic) == 2);
    STATIC_REQUIRE(static_cast<u32>(WindowAdaptationFilter::Lanczos) == 3);
    STATIC_REQUIRE(static_cast<u32>(WindowAdaptationFilter::Fsr1) == 4);
}

TEST_CASE("WindowAdaptationFilter accepts every declared value", "[common][settings]") {
    using Settings::WindowAdaptationFilter;

    for (const auto filter : {WindowAdaptationFilter::Nearest, WindowAdaptationFilter::Bilinear,
                              WindowAdaptationFilter::Bicubic, WindowAdaptationFilter::Lanczos,
                              WindowAdaptationFilter::Fsr1}) {
        REQUIRE(Settings::IsValidWindowAdaptationFilter(filter));
        REQUIRE(static_cast<u32>(Settings::SanitizeWindowAdaptationFilter(filter)) ==
                static_cast<u32>(filter));
    }
}

TEST_CASE("WindowAdaptationFilter falls back to Bilinear for unknown values",
          "[common][settings]") {
    using Settings::WindowAdaptationFilter;

    for (const u32 value : {5u, 42u, 0xFFFF'FFFFu}) {
        const auto unknown = static_cast<WindowAdaptationFilter>(value);
        REQUIRE_FALSE(Settings::IsValidWindowAdaptationFilter(unknown));
        REQUIRE(static_cast<u32>(Settings::SanitizeWindowAdaptationFilter(unknown)) ==
                static_cast<u32>(WindowAdaptationFilter::Bilinear));
    }
}
