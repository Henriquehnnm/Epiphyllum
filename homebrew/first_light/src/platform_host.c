// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "platform.h"

#include <stddef.h>

static u32 first_light_host_top_pixels[FIRST_LIGHT_TOP_WIDTH * FIRST_LIGHT_TOP_HEIGHT];
static u32 first_light_host_bottom_pixels[FIRST_LIGHT_BOTTOM_WIDTH * FIRST_LIGHT_BOTTOM_HEIGHT];

void platform_init(void) {}

surface_t platform_top_surface(void) {
    surface_t surface = {first_light_host_top_pixels, FIRST_LIGHT_TOP_WIDTH,
                         FIRST_LIGHT_TOP_HEIGHT};
    return surface;
}

surface_t platform_bottom_surface(void) {
    surface_t surface = {first_light_host_bottom_pixels, FIRST_LIGHT_BOTTOM_WIDTH,
                         FIRST_LIGHT_BOTTOM_HEIGHT};
    return surface;
}

void platform_end_frame(void) {}

void platform_shutdown(void) {}