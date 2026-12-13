// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#pragma once

#include "game.h"
#include "platform.h"

void render_frame(const game_state_t* state, surface_t* top, surface_t* bottom);
void render_clear(surface_t* surface, u32 color);