// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include "platform.h"

typedef enum scene {
    SCENE_TITLE = 0,
    SCENE_PLAY = 1,
    SCENE_BLOOM = 2,
    SCENE_GALLERY = 3,
} scene_t;

typedef struct vec2 {
    float x;
    float y;
} vec2_t;

typedef struct particle {
    vec2_t position;
    vec2_t velocity;
    float life;
    float size;
    u32 color;
} particle_t;

typedef struct game_state {
    u32 tick;
    u32 selected_photo;

    bool photo_mode;
    bool paused;
    bool interactive;

    scene_t scene;
    u32 collected;
    bool collected_seeds[FIRST_LIGHT_SEED_COUNT];

    vec2_t player;
    vec2_t player_velocity;
    vec2_t seeds[FIRST_LIGHT_SEED_COUNT];

    float bloom;
    float title_time;
    float attract_time;
    float reset_timer;
    u32 seed;

    vec2_t stars[FIRST_LIGHT_STAR_COUNT];
    u32 star_brightness[FIRST_LIGHT_STAR_COUNT];
    vec2_t dust[FIRST_LIGHT_DUST_COUNT];
    u32 dust_speed[FIRST_LIGHT_DUST_COUNT];
    u32 dust_brightness[FIRST_LIGHT_DUST_COUNT];

    particle_t particles[256];
    u32 particle_count;

    float preview_burst;
} game_state_t;

void game_init(game_state_t* state, u32 seed);
void game_update(game_state_t* state, const input_state_t* input);
void game_load_photo(game_state_t* state, u32 photo_index);
u32 game_deterministic_hash(u32 value);
const char* game_scene_name(const game_state_t* state);