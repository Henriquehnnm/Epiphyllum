// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

#define FIRST_LIGHT_TOP_WIDTH 400u
#define FIRST_LIGHT_TOP_HEIGHT 240u
#define FIRST_LIGHT_BOTTOM_WIDTH 320u
#define FIRST_LIGHT_BOTTOM_HEIGHT 240u

#define FIRST_LIGHT_SEED_COUNT 5
#define FIRST_LIGHT_STAR_COUNT 64
#define FIRST_LIGHT_DUST_COUNT 64
#define FIRST_LIGHT_PHOTO_COUNT 3

typedef struct surface {
    u32* pixels;
    u32 width;
    u32 height;
} surface_t;

typedef struct input_state {
    bool up;
    bool down;
    bool left;
    bool right;
    bool confirm;
    bool photo;
    bool resume;
    bool restart;
} input_state_t;

void platform_init(void);
surface_t platform_top_surface(void);
surface_t platform_bottom_surface(void);
void platform_end_frame(void);
void platform_shutdown(void);