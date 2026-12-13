// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include "game.h"
#include "render.h"

#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>

#define FIRST_LIGHT_PREVIEW_FRAMES 12
#define FIRST_LIGHT_PREVIEW_TICKS 240

static int write_ppm(const char* path, const surface_t* surface) {
    FILE* file = fopen(path, "wb");
    if (file == NULL) {
        return -1;
    }

    if (fprintf(file, "P6\n%u %u\n255\n", surface->width, surface->height) < 0) {
        fclose(file);
        return -1;
    }

    for (u32 y = 0; y < surface->height; ++y) {
        for (u32 x = 0; x < surface->width; ++x) {
            const u32 pixel = surface->pixels[(size_t)y * surface->width + (size_t)x];
            const u8 channels[3] = {(u8)((pixel >> 16) & 0xFFu),
                                    (u8)((pixel >> 8) & 0xFFu),
                                    (u8)(pixel & 0xFFu)};
            if (fwrite(channels, 1, sizeof(channels), file) != sizeof(channels)) {
                fclose(file);
                return -1;
            }
        }
    }

    return fclose(file) == 0 ? 0 : -1;
}

static int write_frame(const char* output_directory, const char* label, u32 tick,
                       const surface_t* surface) {
    char path[256];
    const int written = snprintf(path, sizeof(path), "%s/%s_%03u.ppm", output_directory,
                                 label, tick);
    if (written < 0 || written >= (int)sizeof(path)) {
        return -1;
    }

    return write_ppm(path, surface);
}

static const input_state_t first_light_preview_no_input = {false, false, false, false,
                                                           false, false, false, false};

int main(int argc, char** argv) {
    const char* output_directory = argc > 1 ? argv[1] : "build-host/frames";
    game_state_t state;

    if (mkdir(output_directory, 0755) != 0 && errno != EEXIST) {
        fprintf(stderr, "failed to create %s\n", output_directory);
        return 1;
    }

    platform_init();
    game_init(&state, 20260213u);

    for (u32 frame = 0; frame < FIRST_LIGHT_PREVIEW_FRAMES; ++frame) {
        const u32 start_tick = frame * (FIRST_LIGHT_PREVIEW_TICKS / FIRST_LIGHT_PREVIEW_FRAMES);

        while (state.tick < start_tick) {
            game_update(&state, &first_light_preview_no_input);
        }

        surface_t top = platform_top_surface();
        surface_t bottom = platform_bottom_surface();
        render_frame(&state, &top, &bottom);

        if (write_frame(output_directory, "top", state.tick, &top) != 0 ||
            write_frame(output_directory, "bottom", state.tick, &bottom) != 0) {
            fprintf(stderr, "failed to write preview frames in %s\n", output_directory);
            platform_shutdown();
            return 1;
        }
    }

    platform_shutdown();
    return 0;
}