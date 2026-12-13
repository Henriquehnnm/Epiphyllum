// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "font.h"
#include "game.h"
#include "render.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static const input_state_t smoke_no_input = {false, false, false, false,
                                             false, false, false, false};

static size_t smoke_count_painted(surface_t* surface) {
    size_t painted = 0;
    const u32 expected = 0u;

    for (u32 y = 0; y < surface->height; ++y) {
        for (u32 x = 0; x < surface->width; ++x) {
            if (surface->pixels[(size_t)y * surface->width + (size_t)x] != expected) {
                painted += 1u;
            }
        }
    }

    return painted;
}

int main(void) {
    game_state_t state;
    game_state_t second_state;

    assert(game_deterministic_hash(12345u) == game_deterministic_hash(12345u));
    assert(game_deterministic_hash(12345u) != game_deterministic_hash(12346u));

    assert(font_measure_text("A", 1u, 1u).width == 3);
    assert(font_measure_text("", 2u, 1u).width == 0);

    game_init(&state, 20260213u);
    assert(state.scene == SCENE_TITLE);
    assert(state.tick == 0u);

    for (u32 i = 0; i < 240u; ++i) {
        game_update(&state, &smoke_no_input);
    }

    assert(state.tick == 240u);
    assert(state.scene == SCENE_PLAY);
    assert(state.interactive == false);
    assert(state.photo_mode == false);

    game_init(&second_state, 20260213u);
    for (u32 i = 0; i < 100u; ++i) {
        game_update(&second_state, &smoke_no_input);
    }

    assert(second_state.tick == state.tick - 140u);

    surface_t top = platform_top_surface();
    surface_t bottom = platform_bottom_surface();
    render_clear(&top, 0u);
    render_clear(&bottom, 0u);
    render_frame(&state, &top, &bottom);

    assert(smoke_count_painted(&top) > (size_t)(top.width * top.height * 9u / 10u));
    assert(smoke_count_painted(&bottom) > (size_t)(bottom.width * bottom.height * 9u / 10u));

    // Font regression: the "A" glyph must remain exactly the 3x5 pattern we
    // authored, so a shifted glyph table cannot pass silently.
    static const char* const glyph_a_pattern[5] = {".#.", "#.#", "###", "#.#", "#.#"};
    surface_t font_surface = platform_top_surface();
    render_clear(&font_surface, 0u);
    font_draw_text(&font_surface, "A", 3, 7, NULL, 1u, 1u, 0xFFFFFFFFu);
    for (u32 row = 0; row < 5u; ++row) {
        for (u32 column = 0; column < 3u; ++column) {
            const u32 pixel =
                font_surface.pixels[(size_t)(7 + row) * font_surface.width +
                                    (size_t)(3 + column)];
            const bool expected = glyph_a_pattern[row][column] == '#';
            assert((pixel != 0u) == expected);
        }
    }

    printf("first_light smoke test: OK\n");
    return 0;
}