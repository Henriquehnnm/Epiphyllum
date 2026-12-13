// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include "platform.h"

typedef struct font_glyph {
    const char* rows[5];
} font_glyph_t;

typedef struct font_text_metrics {
    s32 width;
    s32 height;
} font_text_metrics_t;

font_text_metrics_t font_measure_text(const char* text, u32 scale, u32 spacing);
void font_draw_text(surface_t* surface, const char* text, s32 x, s32 y,
                    font_text_metrics_t* metrics, u32 scale, u32 spacing, u32 color);