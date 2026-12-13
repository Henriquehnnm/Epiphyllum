// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "render.h"

#include "font.h"

#include <stddef.h>

#define FIRST_LIGHT_PACK_RGB(r, g, b) \
    (0xFF000000u | ((u32)((r)&0xFFu) << 16) | ((u32)((g)&0xFFu) << 8) | (u32)((b)&0xFFu))

#define FIRST_LIGHT_DEEP_BLUE FIRST_LIGHT_PACK_RGB(6, 17, 31)
#define FIRST_LIGHT_TEAL FIRST_LIGHT_PACK_RGB(0, 161, 179)
#define FIRST_LIGHT_CYAN FIRST_LIGHT_PACK_RGB(49, 209, 223)
#define FIRST_LIGHT_LIGHT FIRST_LIGHT_PACK_RGB(236, 253, 255)
#define FIRST_LIGHT_GOLD FIRST_LIGHT_PACK_RGB(255, 233, 168)

void render_clear(surface_t* surface, u32 color) {
    for (u32 y = 0; y < surface->height; ++y) {
        u32* row = surface->pixels + (size_t)y * surface->width;
        for (u32 x = 0; x < surface->width; ++x) {
            row[x] = color;
        }
    }
}

static u32 render_mix(u32 from, u32 to, float amount) {
    if (amount < 0.0f) {
        amount = 0.0f;
    }
    if (amount > 1.0f) {
        amount = 1.0f;
    }

    const u32 from_r = (from >> 16) & 0xFFu;
    const u32 from_g = (from >> 8) & 0xFFu;
    const u32 from_b = from & 0xFFu;
    const u32 to_r = (to >> 16) & 0xFFu;
    const u32 to_g = (to >> 8) & 0xFFu;
    const u32 to_b = to & 0xFFu;

    const u32 r = (u32)((float)from_r * (1.0f - amount) + (float)to_r * amount);
    const u32 g = (u32)((float)from_g * (1.0f - amount) + (float)to_g * amount);
    const u32 b = (u32)((float)from_b * (1.0f - amount) + (float)to_b * amount);
    return FIRST_LIGHT_PACK_RGB(r, g, b);
}

static u32 render_blend(u32 destination, u32 source, float amount) {
    return render_mix(destination, source, amount);
}

static void render_put_pixel(surface_t* surface, s32 x, s32 y, u32 color) {
    if (x < 0 || y < 0 || (u32)x >= surface->width || (u32)y >= surface->height) {
        return;
    }

    surface->pixels[(size_t)y * surface->width + (size_t)x] = color;
}

static void render_fill_circle(surface_t* surface, float center_x, float center_y,
                               float radius, u32 color) {
    const float radius_squared = radius * radius;
    const s32 min_x = (s32)(center_x - radius - 1.0f);
    const s32 max_x = (s32)(center_x + radius + 1.0f);
    const s32 min_y = (s32)(center_y - radius - 1.0f);
    const s32 max_y = (s32)(center_y + radius + 1.0f);

    for (s32 y = min_y; y <= max_y; ++y) {
        for (s32 x = min_x; x <= max_x; ++x) {
            const float dx = (float)x - center_x;
            const float dy = (float)y - center_y;
            const float distance_squared = dx * dx + dy * dy;
            if (distance_squared > radius_squared) {
                continue;
            }

            render_put_pixel(surface, x, y, color);
        }
    }
}

static void render_glow(surface_t* surface, float center_x, float center_y, float radius,
                        u32 color, float intensity) {
    const float outer_radius = radius * 2.6f;
    const float outer_radius_squared = outer_radius * outer_radius;
    const s32 min_x = (s32)(center_x - outer_radius - 1.0f);
    const s32 max_x = (s32)(center_x + outer_radius + 1.0f);
    const s32 min_y = (s32)(center_y - outer_radius - 1.0f);
    const s32 max_y = (s32)(center_y + outer_radius + 1.0f);

    for (s32 y = min_y; y <= max_y; ++y) {
        for (s32 x = min_x; x <= max_x; ++x) {
            const float dx = (float)x - center_x;
            const float dy = (float)y - center_y;
            const float distance_squared = dx * dx + dy * dy;
            if (distance_squared > outer_radius_squared) {
                continue;
            }

            const s32 pixel_x_low = x;
            const s32 pixel_y_low = y;
            if (pixel_x_low < 0 || pixel_y_low < 0 ||
                (u32)pixel_x_low >= surface->width ||
                (u32)pixel_y_low >= surface->height) {
                continue;
            }

            const float distance = 1.0f - distance_squared / outer_radius_squared;
            const float amount = distance * intensity;
            const u32 destination = surface->pixels[(size_t)pixel_y_low * surface->width +
                                                    (size_t)pixel_x_low];
            render_put_pixel(surface, x, y,
                             render_blend(destination, color, amount));
        }
    }
}

static void render_vertical_gradient(surface_t* surface, u32 top_color, u32 bottom_color) {
    for (u32 y = 0; y < surface->height; ++y) {
        const float amount = (float)y / (float)(surface->height - 1u);
        const u32 color = render_mix(top_color, bottom_color, amount);
        u32* row = surface->pixels + (size_t)y * surface->width;
        for (u32 x = 0; x < surface->width; ++x) {
            row[x] = color;
        }
    }
}

static void render_center_text(surface_t* surface, const char* text, s32 y, u32 scale,
                               u32 color) {
    const font_text_metrics_t metrics = font_measure_text(text, scale, 1u);
    const s32 x = ((s32)surface->width - metrics.width) / 2;
    font_draw_text(surface, text, x, y, NULL, scale, 1u, color);
}

static void render_rounded_hud_panel(surface_t* surface, s32 x, s32 y, s32 width, s32 height,
                                     u32 color) {
    for (s32 row = y; row < y + height; ++row) {
        for (s32 column = x; column < x + width; ++column) {
            const u32 local_x = (u32)(column - x);
            const u32 local_y = (u32)(row - y);
            if ((local_x < 4u || local_x >= (u32)width - 4u) &&
                (local_y < 4u || local_y >= (u32)height - 4u)) {
                continue;
            }

            const u32 destination =
                surface->pixels[(size_t)row * surface->width + (size_t)column];
            render_put_pixel(surface, column, row,
                             render_blend(destination, color, 0.72f));
        }
    }
}

void render_frame(const game_state_t* state, surface_t* top, surface_t* bottom) {
    (void)state;

    render_vertical_gradient(top, FIRST_LIGHT_DEEP_BLUE, FIRST_LIGHT_PACK_RGB(10, 45, 61));
    render_glow(top, 200.0f, 96.0f, 52.0f, FIRST_LIGHT_TEAL, 0.35f);
    render_center_text(top, "EPIPHYLLUM", 86u, 3u, FIRST_LIGHT_LIGHT);
    render_center_text(top, "FIRST LIGHT", 120u, 3u, FIRST_LIGHT_CYAN);
    render_center_text(top, "HOME PREVIEW", 202u, 2u, FIRST_LIGHT_GOLD);

    render_vertical_gradient(bottom, FIRST_LIGHT_DEEP_BLUE, FIRST_LIGHT_PACK_RGB(7, 24, 38));
    render_rounded_hud_panel(bottom, 28, 74, 264, 94, FIRST_LIGHT_DEEP_BLUE);
    render_center_text(bottom, "FIRST LIGHT", 92u, 2u, FIRST_LIGHT_LIGHT);
    render_center_text(bottom, "ORIGINAL HOME DEMO", 122u, 2u, FIRST_LIGHT_CYAN);

    for (u32 i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
        const float center_x = 88.0f + (float)i * 36.0f;
        const float center_y = 192.0f;
        const bool collected = state != NULL && state->collected_seeds[i];
        render_fill_circle(bottom, center_x, center_y, collected ? 9.0f : 6.0f,
                           collected ? FIRST_LIGHT_GOLD : FIRST_LIGHT_TEAL);
    }
}