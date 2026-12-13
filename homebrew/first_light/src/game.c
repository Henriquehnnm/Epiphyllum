// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "game.h"

#include <stddef.h>

static float first_light_tick_seconds = 1.0f / 60.0f;

u32 game_deterministic_hash(u32 value) {
    // splitmix32-style finalizer: deterministic across platforms and compilers.
    value += 0x9E3779B9u;
    value ^= value >> 16;
    value *= 0x21F0AAADu;
    value ^= value >> 15;
    value *= 0x735A2D97u;
    value ^= value >> 15;
    return value;
}

static void game_init_seed_layout(game_state_t* state) {
    const float radius_x = 145.0f;
    const float radius_y = 82.0f;
    const float center_x = FIRST_LIGHT_TOP_WIDTH * 0.5f;
    const float center_y = FIRST_LIGHT_TOP_HEIGHT * 0.5f;

    for (u32 i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
        const float angle = (6.2831853f / FIRST_LIGHT_SEED_COUNT) * (float)i - 1.5707963f;
        state->seeds[i].x = center_x + radius_x * (angle * 0.18f);
        state->seeds[i].y = center_y + radius_y * (angle * 0.42f);
        state->collected_seeds[i] = false;
    }

    state->player.x = FIRST_LIGHT_TOP_WIDTH * 0.5f;
    state->player.y = FIRST_LIGHT_TOP_HEIGHT * 0.78f;
    state->player_velocity.x = 0.0f;
    state->player_velocity.y = 0.0f;
}

void game_init(game_state_t* state, u32 seed) {
    for (size_t i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
        state->collected_seeds[i] = false;
    }
    for (size_t i = 0; i < 256; ++i) {
        state->particles[i].position.x = 0.0f;
        state->particles[i].position.y = 0.0f;
        state->particles[i].velocity.x = 0.0f;
        state->particles[i].velocity.y = 0.0f;
        state->particles[i].life = 0.0f;
        state->particles[i].size = 0.0f;
        state->particles[i].color = 0u;
    }

    state->tick = 0;
    state->selected_photo = 0;
    state->photo_mode = false;
    state->interactive = false;
    state->scene = SCENE_TITLE;
    state->collected = 0;
    state->bloom = 0.0f;
    state->title_time = 0.0f;
    state->attract_time = 0.0f;
    state->seed = seed;
    state->particle_count = 0;
    state->preview_burst = 0.0f;

    game_init_seed_layout(state);
}

void game_update(game_state_t* state, const input_state_t* input) {
    (void)input;

    state->tick += 1u;
    state->title_time += first_light_tick_seconds;

    if (state->scene == SCENE_TITLE && !state->interactive) {
        state->attract_time += first_light_tick_seconds;
        if (state->attract_time >= 2.0f) {
            state->scene = SCENE_PLAY;
        }
    }
}

const char* game_scene_name(const game_state_t* state) {
    switch (state->scene) {
    case SCENE_TITLE:
        return "TITLE";
    case SCENE_PLAY:
        return "PLAY";
    case SCENE_BLOOM:
        return "BLOOM";
    case SCENE_GALLERY:
    default:
        return "GALLERY";
    }
}