// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.
//
// Ambient background source: samples only the top screen, applying a
// Cover crop and mapping the rotated 3DS framebuffer into screen space.

//? #version 430 core

precision highp float;
precision highp int;

layout(location = 0) in vec2 frag_tex_coord;
layout(location = 0) out vec4 color;

layout(binding = 0) uniform sampler2D source_texture;

// left, top, right, bottom in screen-space UV coordinates.
uniform vec4 source_rect;
uniform int source_orientation;
uniform vec2 crop_scale;
uniform float overscan;

// Maps a logical screen-aligned UV (x horizontal, y top-down) into the source
// texture, following the same vertex convention as the composition passes.
vec2 MapToSource(vec2 screen) {
    float left = source_rect.x;
    float top = source_rect.y;
    float right = source_rect.z;
    float bottom = source_rect.w;
    switch (source_orientation) {
    case 0: // Landscape
        return vec2(mix(bottom, top, screen.y), mix(left, right, screen.x));
    case 1: // Portrait
        return vec2(mix(bottom, top, screen.x), mix(right, left, screen.y));
    case 2: // LandscapeFlipped
        return vec2(mix(top, bottom, screen.y), mix(right, left, screen.x));
    default: // PortraitFlipped
        return vec2(mix(top, bottom, screen.x), mix(left, right, screen.y));
    }
}

void main() {
    vec2 screen = vec2(frag_tex_coord.x, 1.0 - frag_tex_coord.y);
    screen = 0.5 + (screen - 0.5) * crop_scale;
    screen = 0.5 + (screen - 0.5) / overscan;
    color = texture(source_texture, MapToSource(screen));
}