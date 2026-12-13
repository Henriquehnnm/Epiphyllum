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

static void game_init_environment(game_state_t* state) {
    for (u32 i = 0; i < FIRST_LIGHT_STAR_COUNT; ++i) {
        const u32 hash = game_deterministic_hash(i * 747796405u + state->seed);
        state->stars[i].x = (float)(hash % (FIRST_LIGHT_TOP_WIDTH - 8u)) + 4.0f;
        state->stars[i].y = (float)((hash >> 8) % 168u) + 6.0f;
        state->star_brightness[i] = 70u + (hash >> 16) % 90u;
    }

    for (u32 i = 0; i < FIRST_LIGHT_DUST_COUNT; ++i) {
        const u32 hash = game_deterministic_hash(i * 2654435761u + state->seed + 17u);
        state->dust[i].x = (float)(hash % (FIRST_LIGHT_TOP_WIDTH + 32u)) - 16.0f;
        state->dust[i].y = (float)(FIRST_LIGHT_TOP_HEIGHT + 12u) -
                           (float)((hash >> 9) % 260u);
        state->dust_speed[i] = 7u + (hash >> 17) % 26u;
        state->dust_brightness[i] = 45u + (hash >> 11) % 65u;
    }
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
    game_init_environment(state);
}

static void game_update_environment(game_state_t* state) {
    for (u32 i = 0; i < FIRST_LIGHT_DUST_COUNT; ++i) {
        state->dust[i].y -= (float)state->dust_speed[i] * first_light_tick_seconds;
        if (state->dust[i].y < -12.0f) {
            state->dust[i].y += FIRST_LIGHT_TOP_HEIGHT + 24.0f;
        }
    }
}

void game_update(game_state_t* state, const input_state_t* input) {
    (void)input;

    state->tick += 1u;
    state->title_time += first_light_tick_seconds;
    game_update_environment(state);

    if (state->scene == SCENE_TITLE && !state->interactive) {
        state->attract_time += first_light_tick_seconds;
        if (state->attract_time >= 2.0f) {
            state->scene = SCENE_PLAY;
        }
    }
}

void game_load_photo(game_state_t* state, u32 photo_index) {
    if (photo_index >= FIRST_LIGHT_PHOTO_COUNT) {
        photo_index = 0;
    }

    game_init(state, 20260213u);

    state->photo_mode = true;
    state->scene = SCENE_GALLERY;
    state->selected_photo = photo_index;
    state->particle_count = 0;

    const u32 photo_ticks[FIRST_LIGHT_PHOTO_COUNT] = {48u, 174u, 286u};
    state->tick = photo_ticks[photo_index];

    if (photo_index == 0) {
        state->scene = SCENE_TITLE;
        state->collected = 0;
        state->bloom = 0.0f;
        state->title_time = 0.9f;
        state->attract_time = 0.9f;
        state->player.x = FIRST_LIGHT_TOP_WIDTH * 0.5f;
        state->player.y = 198.0f;
        return;
    }

    if (photo_index == 1) {
        state->scene = SCENE_PLAY;
        state->collected = 3;
        for (u32 i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
            state->collected_seeds[i] = i < 3u;
        }
        state->bloom = 0.28f;
        state->player.x = 304.0f;
        state->player.y = 152.0f;
        return;
    }

    state->scene = SCENE_BLOOM;
    state->collected = FIRST_LIGHT_SEED_COUNT;
    for (u32 i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
        state->collected_seeds[i] = true;
    }
    state->bloom = 1.0f;
    state->player.x = FIRST_LIGHT_TOP_WIDTH * 0.5f;
    state->player.y = 128.0f;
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