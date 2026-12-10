// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.
//
// Temporal smoothing of the ambient background.

//? #version 430 core

precision highp float;
precision highp int;

layout(location = 0) in vec2 frag_tex_coord;
layout(location = 0) out vec4 color;

layout(binding = 0) uniform sampler2D previous_texture;
layout(binding = 1) uniform sampler2D current_texture;
uniform float temporal_weight;

void main() {
    vec4 current = texture(current_texture, frag_tex_coord);
    vec4 previous = texture(previous_texture, frag_tex_coord);
    color = mix(current, previous, temporal_weight);
}