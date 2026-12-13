// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "font.h"

#include <stddef.h>

static const char* const glyph_space[] = {"...", "...", "...", "...", "..."};

static const char* const glyph_a[] = {".#.", "#.#", "###", "#.#", "#.#"};
static const char* const glyph_b[] = {"##.", "#.#", "##.", "#.#", "##."};
static const char* const glyph_c[] = {".##", "#..", "#..", "#..", ".##"};
static const char* const glyph_d[] = {"##.", "#.#", "#.#", "#.#", "##."};
static const char* const glyph_e[] = {"###", "#..", "##.", "#..", "###"};
static const char* const glyph_f[] = {"###", "#..", "##.", "#..", "#.."};
static const char* const glyph_g[] = {".##", "#..", "#.#", "#.#", ".##"};
static const char* const glyph_h[] = {"#.#", "#.#", "###", "#.#", "#.#"};
static const char* const glyph_i[] = {"###", ".#.", ".#.", ".#.", "###"};
static const char* const glyph_j[] = {"..#", "..#", "..#", "#.#", ".#."};
static const char* const glyph_k[] = {"#.#", "#.#", "##.", "#.#", "#.#"};
static const char* const glyph_l[] = {"#..", "#..", "#..", "#..", "###"};
static const char* const glyph_m[] = {"#.#", "###", "###", "#.#", "#.#"};
static const char* const glyph_n[] = {"#.#", "###", "###", "###", "#.#"};
static const char* const glyph_o[] = {".#.", "#.#", "#.#", "#.#", ".#."};
static const char* const glyph_p[] = {"###", "#.#", "###", "#..", "#.."};
static const char* const glyph_q[] = {".#.", "#.#", "#.#", "###", "..#"};
static const char* const glyph_r[] = {"##.", "#.#", "##.", "#.#", "#.#"};
static const char* const glyph_s[] = {".##", "#..", ".#.", "..#", "##."};
static const char* const glyph_t[] = {"###", ".#.", ".#.", ".#.", ".#."};
static const char* const glyph_u[] = {"#.#", "#.#", "#.#", "#.#", "###"};
static const char* const glyph_v[] = {"#.#", "#.#", "#.#", "#.#", ".#."};
static const char* const glyph_w[] = {"#.#", "#.#", "###", "###", "#.#"};
static const char* const glyph_x[] = {"#.#", "#.#", ".#.", "#.#", "#.#"};
static const char* const glyph_y[] = {"#.#", "#.#", ".#.", ".#.", ".#."};
static const char* const glyph_z[] = {"###", "..#", ".#.", "#..", "###"};

static const char* const glyph_0[] = {"###", "#.#", "#.#", "#.#", "###"};
static const char* const glyph_1[] = {".#.", "##.", ".#.", ".#.", "###"};
static const char* const glyph_2[] = {"##.", "..#", ".#.", "#..", "###"};
static const char* const glyph_3[] = {"##.", "..#", ".#.", "..#", "##."};
static const char* const glyph_4[] = {"#.#", "#.#", "###", "..#", "..#"};
static const char* const glyph_5[] = {"###", "#..", "##.", "..#", "##."};
static const char* const glyph_6[] = {".##", "#..", "###", "#.#", "###"};
static const char* const glyph_7[] = {"###", "..#", ".#.", ".#.", ".#."};
static const char* const glyph_8[] = {"###", "#.#", "###", "#.#", "###"};
static const char* const glyph_9[] = {"###", "#.#", "###", "..#", "##."};

static const char* const glyph_colon[] = {"...", ".#.", "...", ".#.", "..."};
static const char* const glyph_dash[] = {"...", "###", "...", "...", "..."};
static const char* const glyph_dot[] = {"...", "...", "...", "...", ".#."};
static const char* const glyph_slash[] = {"..#", "..#", ".#.", "#..", "#.."};

static const char* const* const first_light_glyph_table[] = {
    glyph_space, // space
    glyph_space, // !
    glyph_space, // "
    glyph_space, // #
    glyph_space, // $
    glyph_space, // %
    glyph_space, // &
    glyph_space, // '
    glyph_space, // (
    glyph_space, // )
    glyph_space, // *
    glyph_space, // +
    glyph_space, // ,
    glyph_dash,   // -
    glyph_dot,    // .
    glyph_slash,  // /

    glyph_0, glyph_1, glyph_2, glyph_3, glyph_4,
    glyph_5, glyph_6, glyph_7, glyph_8, glyph_9,

    glyph_colon,  // :
    glyph_space,  // ;
    glyph_space,  // <
    glyph_space,  // =
    glyph_space,  // >
    glyph_space,  // ?
    glyph_space,  // @

    glyph_a, glyph_b, glyph_c, glyph_d, glyph_e,
    glyph_f, glyph_g, glyph_h, glyph_i, glyph_j,
    glyph_k, glyph_l, glyph_m, glyph_n, glyph_o,
    glyph_p, glyph_q, glyph_r, glyph_s, glyph_t,
    glyph_u, glyph_v, glyph_w, glyph_x, glyph_y,
    glyph_z,

    glyph_space, // [
    glyph_slash, // backslash
    glyph_space, // ]
    glyph_space, // ^
    glyph_space, // _
    glyph_space, // `
};

#define FIRST_LIGHT_GLYPH_TABLE_SIZE \
    (sizeof(first_light_glyph_table) / sizeof(first_light_glyph_table[0]))

static const char* const* font_lookup_glyph(char character) {
    const unsigned char index = (unsigned char)character;
    const size_t table_index = index - 32u;

    if (table_index >= FIRST_LIGHT_GLYPH_TABLE_SIZE) {
        return glyph_space;
    }

    return first_light_glyph_table[table_index];
}

font_text_metrics_t font_measure_text(const char* text, u32 scale, u32 spacing) {
    font_text_metrics_t metrics = {0, (s32)(5u * scale)};
    u32 advance = 0;
    const char* cursor = text;

    if (text == NULL) {
        return metrics;
    }

    while (*cursor != '\0') {
        if (*cursor == '\n') {
            cursor += 1;
            continue;
        }

        advance += (3u + spacing);
        cursor += 1;
    }

    if (advance > 0) {
        advance -= spacing;
    }
    metrics.width = (s32)(advance * scale);
    return metrics;
}

void font_draw_text(surface_t* surface, const char* text, s32 x, s32 y,
                    font_text_metrics_t* metrics, u32 scale, u32 spacing, u32 color) {
    s32 cursor_x = x;
    s32 cursor_y = y;
    const char* cursor = text;
    font_text_metrics_t measured = font_measure_text(text, scale, spacing);

    if (metrics != NULL) {
        *metrics = measured;
    }

    if (text == NULL) {
        return;
    }

    while (*cursor != '\0') {
        if (*cursor == '\n') {
            cursor_x = x;
            cursor_y += (s32)(5u * scale + 2u);
            cursor += 1;
            continue;
        }

        const char* const* glyph = font_lookup_glyph(*cursor);
        for (u32 row = 0; row < 5u; ++row) {
            const char* pattern = glyph[row];
            for (u32 column = 0; column < 3u; ++column) {
                if (pattern[column] != '#') {
                    continue;
                }

                const s32 start_x = cursor_x + (s32)(column * scale);
                const s32 start_y = cursor_y + (s32)(row * scale);
                for (u32 sy = 0; sy < scale; ++sy) {
                    const s32 pixel_y = start_y + (s32)sy;
                    if (pixel_y < 0 || (u32)pixel_y >= surface->height) {
                        continue;
                    }

                    for (u32 sx = 0; sx < scale; ++sx) {
                        const s32 pixel_x = start_x + (s32)sx;
                        if (pixel_x < 0 || (u32)pixel_x >= surface->width) {
                            continue;
                        }
                        surface->pixels[(size_t)pixel_y * surface->width + (size_t)pixel_x] = color;
                    }
                }
            }
        }

        cursor_x += (s32)(3u * scale + spacing);
        cursor += 1;
    }
}