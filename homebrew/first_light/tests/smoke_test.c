// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "font.h"
#include "game.h"
#include "render.h"

#include <assert.h>
#include <stdio.h>

static const input_state_t smoke_no_input = {false, false, false, false,
                                             false, false, false, false};

static u32 smoke_surface_checksum(surface_t* surface) {
    u32 checksum = 2166136261u;

    for (u32 y = 0; y < surface->height; ++y) {
        for (u32 x = 0; x < surface->width; ++x) {
            checksum ^= surface->pixels[(size_t)y * surface->width + (size_t)x];
            checksum *= 16777619u;
        }
    }

    return checksum;
}

static u32 smoke_render_checksum(game_state_t* state, u32 photo_index) {
    surface_t top;
    surface_t bottom;

    game_load_photo(state, photo_index);
    top = platform_top_surface();
    bottom = platform_bottom_surface();
    render_frame(state, &top, &bottom);

    return smoke_surface_checksum(&top) ^ (smoke_surface_checksum(&bottom) * 31u);
}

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

    // Pausing must stop the fixed update loop, and resuming must advance it again.
    game_state_t gameplay_state;
    input_state_t pause_input = smoke_no_input;
    pause_input.resume = true;

    game_init(&gameplay_state, 20260213u);
    game_update(&gameplay_state, &pause_input);
    assert(gameplay_state.paused == true);

    const u32 paused_tick = gameplay_state.tick;
    game_update(&gameplay_state, &smoke_no_input);
    assert(gameplay_state.tick == paused_tick);

    game_update(&gameplay_state, &pause_input);
    assert(gameplay_state.paused == false);
    game_update(&gameplay_state, &smoke_no_input);
    assert(gameplay_state.tick == paused_tick + 1u);

    // Selecting the photo action enters the frozen framings, moves through
    // them, and the resume action returns to play.
    input_state_t photo_input = smoke_no_input;
    photo_input.photo = true;
    game_update(&gameplay_state, &photo_input);
    assert(gameplay_state.photo_mode == true);
    assert(gameplay_state.selected_photo == 0u);

    game_update(&gameplay_state, &photo_input);
    assert(gameplay_state.selected_photo == 1u);
    assert(gameplay_state.tick == 174u);

    input_state_t resume_input = smoke_no_input;
    resume_input.resume = true;
    game_update(&gameplay_state, &resume_input);
    assert(gameplay_state.photo_mode == false);
    assert(gameplay_state.scene == SCENE_PLAY);

    // Directional input starts the interactive game and moves the light.
    input_state_t move_right = smoke_no_input;
    move_right.right = true;
    input_state_t start_input = smoke_no_input;
    start_input.confirm = true;

    game_init(&gameplay_state, 20260213u);
    game_update(&gameplay_state, &start_input);
    assert(gameplay_state.scene == SCENE_PLAY);
    assert(gameplay_state.interactive == true);

    const float start_x = gameplay_state.player.x;
    for (u32 i = 0; i < 20u; ++i) {
        game_update(&gameplay_state, &move_right);
    }
    assert(gameplay_state.player.x > start_x);
    assert(gameplay_state.player.x <= (float)FIRST_LIGHT_TOP_WIDTH);

    // Teleporting the light to each seed deterministically collects all five
    // seeds, spends their particles, and reaches the bloom scene.
    game_init(&gameplay_state, 20260213u);
    gameplay_state.scene = SCENE_PLAY;
    gameplay_state.interactive = true;
    for (u32 seed = 0; seed < FIRST_LIGHT_SEED_COUNT; ++seed) {
        gameplay_state.player.x = gameplay_state.seeds[seed].x;
        gameplay_state.player.y = gameplay_state.seeds[seed].y;
        game_update(&gameplay_state, &smoke_no_input);
    }

    assert(gameplay_state.collected == FIRST_LIGHT_SEED_COUNT);
    assert(gameplay_state.scene == SCENE_BLOOM);
    assert(gameplay_state.bloom == 1.0f);
    assert(gameplay_state.particle_count <= 256u);

    // The first photo framing must stay frozen and reproducible. Rebuilding
    // the same photo state has to produce exactly the same rendered pixels.
    const u32 photo_checksum_first = smoke_render_checksum(&state, 1u);
    const u32 photo_checksum_second = smoke_render_checksum(&state, 1u);
    assert(photo_checksum_first == photo_checksum_second);

    // Each curated framing must describe a distinct scene state.
    game_load_photo(&state, 0u);
    assert(state.scene == SCENE_TITLE);
    assert(state.collected == 0u);
    assert(state.photo_mode == true);

    game_load_photo(&state, 1u);
    assert(state.tick == 174u);
    assert(state.collected == 3u);
    assert(state.bloom == 0.28f);
    assert(state.photo_mode == true);

    game_load_photo(&state, 2u);
    assert(state.tick == 286u);
    assert(state.collected == FIRST_LIGHT_SEED_COUNT);
    assert(state.bloom == 1.0f);
    assert(state.photo_mode == true);

    printf("first_light smoke test: OK\n");
    return 0;
}