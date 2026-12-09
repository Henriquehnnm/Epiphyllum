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

TEST_CASE("Window adaptation settings expose the expected defaults", "[common][settings]") {
    using Settings::WindowAdaptationFilter;

    REQUIRE(Settings::values.window_adaptation_filter.GetLabel() == "window_adaptation_filter");
    REQUIRE(static_cast<u32>(Settings::values.window_adaptation_filter.GetDefault()) ==
            static_cast<u32>(WindowAdaptationFilter::Bilinear));
    REQUIRE(Settings::values.fsr_sharpness.GetLabel() == "fsr_sharpness");
    REQUIRE(Settings::values.fsr_sharpness.GetDefault() == 25);
}

TEST_CASE("fsr_sharpness clamps values to its declared range", "[common][settings]") {
    Settings::SwitchableSetting<u32, true> sharpness{25, 0, 200, "fsr_sharpness_test"};

    sharpness.SetValue(500);
    REQUIRE(sharpness.GetValue() == 200);

    sharpness.SetValue(0);
    REQUIRE(sharpness.GetValue() == 0);
}

TEST_CASE("MigrateFilterMode maps legacy modes", "[common][settings]") {
    using Settings::WindowAdaptationFilter;

    REQUIRE(static_cast<u32>(Settings::MigrateFilterMode(false)) ==
            static_cast<u32>(WindowAdaptationFilter::Nearest));
    REQUIRE(static_cast<u32>(Settings::MigrateFilterMode(true)) ==
            static_cast<u32>(WindowAdaptationFilter::Bilinear));
}

TEST_CASE("MigrateFilterMode is total and constexpr", "[common][settings]") {
    constexpr auto migrated = Settings::MigrateFilterMode(false);
    STATIC_REQUIRE(static_cast<u32>(migrated) == 0);

    constexpr auto migrated_true = Settings::MigrateFilterMode(true);
    STATIC_REQUIRE(static_cast<u32>(migrated_true) == 1);
}

TEST_CASE("Window adaptation migration preserves a valid new value", "[common][settings]") {
    using Settings::WindowAdaptationFilter;

    for (const auto filter : {WindowAdaptationFilter::Nearest, WindowAdaptationFilter::Bilinear,
                              WindowAdaptationFilter::Bicubic, WindowAdaptationFilter::Lanczos,
                              WindowAdaptationFilter::Fsr1}) {
        for (const bool legacy_filter_mode : {false, true}) {
            REQUIRE(static_cast<u32>(Settings::MigrateWindowAdaptationFilter(
                        filter, legacy_filter_mode)) == static_cast<u32>(filter));
        }
    }
}

TEST_CASE("Window adaptation migration handles missing and invalid values", "[common][settings]") {
    using Settings::WindowAdaptationFilter;
    constexpr auto invalid = static_cast<WindowAdaptationFilter>(42);

    REQUIRE(static_cast<u32>(Settings::MigrateWindowAdaptationFilter(std::nullopt, false)) ==
            static_cast<u32>(WindowAdaptationFilter::Nearest));
    REQUIRE(static_cast<u32>(Settings::MigrateWindowAdaptationFilter(std::nullopt, true)) ==
            static_cast<u32>(WindowAdaptationFilter::Bilinear));
    REQUIRE(static_cast<u32>(Settings::MigrateWindowAdaptationFilter(invalid, false)) ==
            static_cast<u32>(WindowAdaptationFilter::Nearest));
    REQUIRE(static_cast<u32>(Settings::MigrateWindowAdaptationFilter(invalid, true)) ==
            static_cast<u32>(WindowAdaptationFilter::Bilinear));

    STATIC_REQUIRE(static_cast<u32>(Settings::MigrateWindowAdaptationFilter(std::nullopt, true)) ==
                   static_cast<u32>(WindowAdaptationFilter::Bilinear));
}
