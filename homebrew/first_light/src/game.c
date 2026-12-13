// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "game.h"

#include <stddef.h>

static float first_light_tick_seconds = 1.0f / 60.0f;
static const float first_light_player_acceleration = 520.0f;
static const float first_light_player_max_speed = 210.0f;
static const float first_light_player_damping = 0.86f;
static const float first_light_player_radius = 8.0f;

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
    state->paused = false;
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

static float game_clamp_magnitude(float value, float limit) {
    if (value > limit) {
        return limit;
    }
    if (value < -limit) {
        return -limit;
    }
    return value;
}

static bool game_has_directional_input(const input_state_t* input) {
    return input->up || input->down || input->left || input->right;
}

static void game_limit_player_position(game_state_t* state) {
    if (state->player.x < first_light_player_radius + 2.0f) {
        state->player.x = first_light_player_radius + 2.0f;
    }
    if (state->player.x > (float)FIRST_LIGHT_TOP_WIDTH - first_light_player_radius - 2.0f) {
        state->player.x = (float)FIRST_LIGHT_TOP_WIDTH - first_light_player_radius - 2.0f;
    }
    if (state->player.y < first_light_player_radius + 2.0f) {
        state->player.y = first_light_player_radius + 2.0f;
    }
    if (state->player.y > (float)FIRST_LIGHT_TOP_HEIGHT - first_light_player_radius - 2.0f) {
        state->player.y = (float)FIRST_LIGHT_TOP_HEIGHT - first_light_player_radius - 2.0f;
    }
}

static void game_apply_player_input(game_state_t* state, const input_state_t* input) {
    const float dt = first_light_tick_seconds;
    const float axis_x = (input->right ? 1.0f : 0.0f) - (input->left ? 1.0f : 0.0f);
    const float axis_y = (input->down ? 1.0f : 0.0f) - (input->up ? 1.0f : 0.0f);

    state->player_velocity.x += axis_x * first_light_player_acceleration * dt;
    state->player_velocity.y += axis_y * first_light_player_acceleration * dt;
    state->player_velocity.x *= first_light_player_damping;
    state->player_velocity.y *= first_light_player_damping;
    state->player_velocity.x =
        game_clamp_magnitude(state->player_velocity.x, first_light_player_max_speed);
    state->player_velocity.y =
        game_clamp_magnitude(state->player_velocity.y, first_light_player_max_speed);

    state->player.x += state->player_velocity.x * dt;
    state->player.y += state->player_velocity.y * dt;
    game_limit_player_position(state);
}

static void game_move_toward_nearest_seed(game_state_t* state) {
    u32 nearest = 0;
    bool found = false;
    float best_distance = 0.0f;

    for (u32 i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
        if (state->collected_seeds[i]) {
            continue;
        }

        const float dx = state->seeds[i].x - state->player.x;
        const float dy = state->seeds[i].y - state->player.y;
        const float distance = dx * dx + dy * dy;
        if (!found || distance < best_distance) {
            found = true;
            best_distance = distance;
            nearest = i;
        }
    }

    if (!found) {
        return;
    }

    const float dt = first_light_tick_seconds;
    const float dx = state->seeds[nearest].x - state->player.x;
    const float dy = state->seeds[nearest].y - state->player.y;
    state->player_velocity.x += dx * 2.4f * dt;
    state->player_velocity.y += dy * 2.4f * dt;
    state->player_velocity.x *=
        first_light_player_damping;
    state->player_velocity.y *= first_light_player_damping;
    state->player_velocity.x =
        game_clamp_magnitude(state->player_velocity.x, first_light_player_max_speed);
    state->player_velocity.y =
        game_clamp_magnitude(state->player_velocity.y, first_light_player_max_speed);
    state->player.x += state->player_velocity.x * dt;
    state->player.y += state->player_velocity.y * dt;
    game_limit_player_position(state);
}

static u32 first_light_gold_color(void) {
    return 0xFFFFE9A8u;
}

static u32 first_light_cyan_color(void) {
    return 0xFF31D1DFu;
}

static void game_spawn_seed_burst(game_state_t* state, u32 seed_index) {
    const u32 requested = 12u;

    for (u32 i = 0; i < requested; ++i) {
        if (state->particle_count >= 256u) {
            break;
        }

        const u32 index = state->particle_count;
        const u32 hash = game_deterministic_hash(index * 374761393u + seed_index * 668265263u +
                                                 state->seed + state->tick);
        particle_t* particle = &state->particles[index];
        const float speed = (float)((hash >> 4) % 120u) + 20.0f;

        particle->position.x = state->player.x;
        particle->position.y = state->player.y;
        particle->velocity.x = speed * (((float)((hash >> 3) % 200u) / 100.0f) - 1.0f);
        particle->velocity.y = speed * (((float)((hash >> 7) % 200u) / 100.0f) - 1.0f) - 24.0f;
        particle->life = 0.55f + (float)((hash >> 13) % 20u) * 0.02f;
        particle->size = (float)((hash >> 17) % 2u) + 1.0f;
        particle->color = (seed_index & 1u) == 0u ? first_light_gold_color()
                                                  : first_light_cyan_color();
        state->particle_count = index + 1u;
    }
}

static void game_update_particles(game_state_t* state) {
    const float dt = first_light_tick_seconds;

    for (u32 i = 0; i < state->particle_count; ++i) {
        particle_t* particle = &state->particles[i];
        particle->life -= dt;
        if (particle->life <= 0.0f) {
            state->particles[i] = state->particles[state->particle_count - 1u];
            state->particle_count -= 1u;
            i -= 1u;
            continue;
        }

        particle->position.x += particle->velocity.x * dt;
        particle->position.y += particle->velocity.y * dt;
        particle->velocity.y += 24.0f * dt;
        if (particle->position.x < -8.0f ||
            particle->position.x > FIRST_LIGHT_TOP_WIDTH + 8.0f ||
            particle->position.y < -8.0f ||
            particle->position.y > FIRST_LIGHT_TOP_HEIGHT + 8.0f) {
            state->particles[i] = state->particles[state->particle_count - 1u];
            state->particle_count -= 1u;
            i -= 1u;
            continue;
        }
    }
}

static void game_collect_seeds(game_state_t* state) {
    for (u32 i = 0; i < FIRST_LIGHT_SEED_COUNT; ++i) {
        if (state->collected_seeds[i]) {
            continue;
        }

        const float dx = state->player.x - state->seeds[i].x;
        const float dy = state->player.y - state->seeds[i].y;
        const float radius = first_light_player_radius + 9.0f;
        if (dx * dx + dy * dy > radius * radius) {
            continue;
        }

        state->collected_seeds[i] = true;
        state->collected += 1u;
        state->bloom = (float)state->collected / (float)FIRST_LIGHT_SEED_COUNT;
        game_spawn_seed_burst(state, i);

        if (state->collected == FIRST_LIGHT_SEED_COUNT) {
            state->scene = SCENE_BLOOM;
            state->bloom = 1.0f;
            state->reset_timer = 0.0f;
            state->player.x = FIRST_LIGHT_TOP_WIDTH * 0.5f;
            state->player.y = FIRST_LIGHT_TOP_HEIGHT * 0.54f;
        }
    }
}

void game_update(game_state_t* state, const input_state_t* input) {
    if (state->photo_mode) {
        if (input->resume) {
            state->photo_mode = false;
            state->paused = false;
            state->interactive = true;
            if (state->scene == SCENE_GALLERY) {
                state->scene = SCENE_PLAY;
            }
            return;
        }

        if (input->photo) {
            game_load_photo(state, (state->selected_photo + 1u) % FIRST_LIGHT_PHOTO_COUNT);
        }

        return;
    }

    if (input->photo) {
        game_load_photo(state, 0u);
        return;
    }

    if (input->resume) {
        state->paused = !state->paused;
        return;
    }

    if (state->paused) {
        return;
    }

    state->tick += 1u;
    state->title_time += first_light_tick_seconds;
    game_update_environment(state);
    game_update_particles(state);

    if (state->scene == SCENE_TITLE && !state->interactive) {
        state->attract_time += first_light_tick_seconds;
        if (game_has_directional_input(input) || input->confirm) {
            state->scene = SCENE_PLAY;
            state->interactive = true;
            state->attract_time = 0.0f;
        } else if (state->attract_time >= 2.0f) {
            state->scene = SCENE_PLAY;
        }
    }

    if (state->scene == SCENE_PLAY) {
        if (state->interactive) {
            game_apply_player_input(state, input);
        } else {
            game_move_toward_nearest_seed(state);
        }

        game_collect_seeds(state);
    } else if (state->scene == SCENE_BLOOM) {
        state->reset_timer += first_light_tick_seconds;
        if (state->reset_timer >= 6.0f) {
            const bool was_interactive = state->interactive;
            game_init(state, state->seed);
            state->interactive = was_interactive;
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