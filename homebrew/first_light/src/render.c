// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "render.h"

#include "font.h"

#include <stddef.h>

#define FIRST_LIGHT_PACK_RGB(r, g, b) \
    (0xFF000000u | ((u32)((r)&0xFFu) << 16) | ((u32)((g)&0xFFu) << 8) | (u32)((b)&0xFFu))

#define FIRST_LIGHT_DEEP_BLUE FIRST_LIGHT_PACK_RGB(5, 15, 28)
#define FIRST_LIGHT_TEAL FIRST_LIGHT_PACK_RGB(0, 161, 179)
#define FIRST_LIGHT_CYAN FIRST_LIGHT_PACK_RGB(49, 209, 223)
#define FIRST_LIGHT_MINT FIRST_LIGHT_PACK_RGB(178, 245, 248)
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
        if (y < 0 || (u32)y >= surface->height) {
            continue;
        }

        for (s32 x = min_x; x <= max_x; ++x) {
            if (x < 0 || (u32)x >= surface->width) {
                continue;
            }

            const float dx = (float)x - center_x;
            const float dy = (float)y - center_y;
            if (dx * dx + dy * dy > radius_squared) {
                continue;
            }

            surface->pixels[(size_t)y * surface->width + (size_t)x] = color;
        }
    }
}

static void render_fill_square(surface_t* surface, s32 x, s32 y, u32 size, u32 color) {
    for (u32 row = 0; row < size; ++row) {
        for (u32 column = 0; column < size; ++column) {
            render_put_pixel(surface, x + (s32)column, y + (s32)row, color);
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
        if (y < 0 || (u32)y >= surface->height) {
            continue;
        }

        for (s32 x = min_x; x <= max_x; ++x) {
            if (x < 0 || (u32)x >= surface->width) {
                continue;
            }

            const float dx = (float)x - center_x;
            const float dy = (float)y - center_y;
            const float distance_squared = dx * dx + dy * dy;
            if (distance_squared > outer_radius_squared) {
                continue;
            }

            const float distance = 1.0f - distance_squared / outer_radius_squared;
            const u32 destination = surface->pixels[(size_t)y * surface->width + (size_t)x];
            render_put_pixel(surface, x, y,
                             render_blend(destination, color, distance * intensity));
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
            if (column < 0 || row < 0 || (u32)column >= surface->width ||
                (u32)row >= surface->height) {
                continue;
            }

            const u32 local_x = (u32)(column - x);
            const u32 local_y = (u32)(row - y);
            if ((local_x < 4u || local_x >= (u32)width - 4u) &&
                (local_y < 4u || local_y >= (u32)height - 4u)) {
                continue;
            }

            const u32 destination =
                surface->pixels[(size_t)row * surface->width + (size_t)column];
            surface->pixels[(size_t)row * surface->width + (size_t)column] =
                render_blend(destination, color, 0.72f);
        }
    }
}

static float render_star_modifier(const game_state_t* state, u32 index) {
    const u32 wave = state->tick * 2u + index * 37u;
    return 0.72f + 0.28f * ((float)((wave / 3u) % 11u) / 10.0f);
}

static void render_stars(const game_state_t* state, surface_t* surface) {
    for (u32 i = 0; i < FIRST_LIGHT_STAR_COUNT; ++i) {
        const float modifier = render_star_modifier(state, i);
        const u32 brightness = (u32)((float)state->star_brightness[i] * modifier);
        const u32 color = FIRST_LIGHT_PACK_RGB((u8)(brightness), (u8)(brightness + 8u),
                                               (u8)(brightness + 16u));
        render_put_pixel(surface, (s32)state->stars[i].x, (s32)state->stars[i].y, color);
    }
}

static void render_dust(const game_state_t* state, surface_t* surface) {
    for (u32 i = 0; i < FIRST_LIGHT_DUST_COUNT; ++i) {
        const u32 brightness = state->dust_brightness[i];
        const u32 color = FIRST_LIGHT_PACK_RGB((u8)(brightness / 3u),
                                               (u8)(brightness / 2u), (u8)brightness);
        const s32 x = (s32)state->dust[i].x;
        const s32 y = (s32)state->dust[i].y;
        const bool large = (i & 3u) == 0u;
        render_fill_square(surface, x, y, large ? 2u : 1u, color);
    }
}

static void render_particles(const game_state_t* state, surface_t* surface) {
    for (u32 i = 0; i < state->particle_count; ++i) {
        const particle_t* particle = &state->particles[i];
        if (particle->life <= 0.0f) {
            continue;
        }

        render_fill_circle(surface, particle->position.x, particle->position.y,
                           particle->size, particle->color);
    }
}

static void render_horizon(surface_t* surface) {
    render_glow(surface, 200.0f, 236.0f, 52.0f, FIRST_LIGHT_TEAL, 0.24f);
    render_glow(surface, 70.0f, 228.0f, 20.0f, FIRST_LIGHT_CYAN, 0.14f);
    render_glow(surface, 330.0f, 228.0f, 20.0f, FIRST_LIGHT_CYAN, 0.14f);
}

static void render_flower(surface_t* surface, float center_x, float center_y,
                          u32 collected_count, const bool collected_seeds[FIRST_LIGHT_SEED_COUNT],
                          float bloom) {
    // Five radial directions, top, upper-right, lower-right, lower-left and
    // upper-left. The values are literals to keep the renderer deterministic
    // and free of per-frame trigonometry.
    static const float petal_directions[FIRST_LIGHT_SEED_COUNT][2] = {
        {0.0000f, -1.0000f}, {0.9511f, -0.3090f}, {0.5878f, 0.8090f},
        {-0.5878f, 0.8090f}, {-0.9511f, -0.3090f},
    };

    render_glow(surface, center_x, center_y, 44.0f, FIRST_LIGHT_TEAL, 0.28f + bloom * 0.20f);

    for (u32 i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
        const bool collected = collected_seeds[i];
        const float direction_x = petal_directions[i][0];
        const float direction_y = petal_directions[i][1];
        const float travel = 20.0f + bloom * 10.0f + (collected ? 12.0f : 5.0f);
        const u32 petal_color = collected
                                    ? render_mix(FIRST_LIGHT_CYAN, FIRST_LIGHT_MINT, bloom)
                                    : FIRST_LIGHT_PACK_RGB(11, 48, 66);

        for (u32 step = 0; step < 5u; ++step) {
            const float progress = (float)step / 4.0f;
            const float distance = 4.0f + progress * travel;
            const float radius =
                13.0f - progress * 8.0f + bloom * 3.0f + (collected ? 3.0f : 0.0f);
            render_fill_circle(surface,
                               center_x + direction_x * distance,
                               center_y + direction_y * distance,
                               radius, petal_color);
        }
    }

    render_glow(surface, center_x, center_y, 20.0f, FIRST_LIGHT_CYAN, 0.30f);
    render_fill_circle(surface, center_x, center_y, 15.0f + bloom * 4.0f,
                       render_mix(FIRST_LIGHT_DEEP_BLUE, FIRST_LIGHT_TEAL, 0.58f));
    render_fill_circle(surface, center_x, center_y, 8.0f + bloom * 2.0f,
                       bloom >= 1.0f ? FIRST_LIGHT_GOLD : FIRST_LIGHT_MINT);

    (void)collected_count;
}

static void render_player(const game_state_t* state, surface_t* surface) {
    render_glow(surface, state->player.x, state->player.y, 10.0f, FIRST_LIGHT_GOLD, 0.34f);
    render_glow(surface, state->player.x, state->player.y, 6.0f, FIRST_LIGHT_LIGHT, 0.60f);
    render_fill_circle(surface, state->player.x, state->player.y, 2.0f, FIRST_LIGHT_LIGHT);
}

static void render_bottom_hud(const game_state_t* state, surface_t* surface) {
    render_rounded_hud_panel(surface, 20, 70, 280, 102, FIRST_LIGHT_DEEP_BLUE);
    render_center_text(surface, "FIRST LIGHT", 88u, 2u, FIRST_LIGHT_LIGHT);
    render_center_text(surface, "EPIPHYLLUM PROJECT", 124u, 2u, FIRST_LIGHT_CYAN);

    for (u32 i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
        const float center_x = 88.0f + (float)i * 36.0f;
        const float center_y = 184.0f;
        const bool collected = state->collected_seeds[i];
        render_fill_circle(surface, center_x, center_y, collected ? 9.0f : 6.0f,
                           collected ? FIRST_LIGHT_GOLD : FIRST_LIGHT_TEAL);
    }

    if (state->paused) {
        render_center_text(surface, "PAUSED", 26u, 2u, FIRST_LIGHT_LIGHT);
    } else if (state->photo_mode) {
        char photo_text[16];
        photo_text[0] = 'P';
        photo_text[1] = 'H';
        photo_text[2] = 'O';
        photo_text[3] = 'T';
        photo_text[4] = 'O';
        photo_text[5] = ' ';
        photo_text[6] = (char)('0' + state->selected_photo + 1);
        photo_text[7] = '/';
        photo_text[8] = (char)('0' + FIRST_LIGHT_PHOTO_COUNT);
        photo_text[9] = '\0';
        render_center_text(surface, photo_text, 26u, 2u, FIRST_LIGHT_GOLD);
    } else {
        render_center_text(surface, "SELECT: PHOTO", 26u, 2u, FIRST_LIGHT_GOLD);
    }
}

void render_frame(const game_state_t* state, surface_t* top, surface_t* bottom) {
    const float center_x = FIRST_LIGHT_TOP_WIDTH * 0.5f;
    const float center_y = 128.0f;

    render_vertical_gradient(top, FIRST_LIGHT_DEEP_BLUE, FIRST_LIGHT_PACK_RGB(9, 46, 64));
    render_stars(state, top);
    render_dust(state, top);
    render_horizon(top);
    render_particles(state, top);

    if (state->scene == SCENE_TITLE) {
        render_flower(top, center_x, center_y, state->collected,
                      state->collected_seeds, state->bloom);
        render_player(state, top);
        render_center_text(top, "EPIPHYLLUM", 38u, 3u, FIRST_LIGHT_LIGHT);
        render_center_text(top, "FIRST LIGHT", 70u, 3u, FIRST_LIGHT_CYAN);
        render_center_text(top, "ORIGINAL HOME DEMO", 196u, 2u, FIRST_LIGHT_GOLD);
    } else {
        render_flower(top, center_x, center_y, state->collected,
                      state->collected_seeds, state->bloom);
        if (state->scene != SCENE_BLOOM) {
            render_player(state, top);
        }
    }

    render_vertical_gradient(bottom, FIRST_LIGHT_DEEP_BLUE, FIRST_LIGHT_PACK_RGB(6, 23, 37));
    render_bottom_hud(state, bottom);
}