// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.
//
// Separable nine-tap ambient blur.

//? #version 430 core

precision highp float;
precision highp int;

layout(location = 0) in vec2 frag_tex_coord;
layout(location = 0) out vec4 color;

layout(binding = 0) uniform sampler2D input_texture;
uniform vec2 blur_direction;

// Binomial kernel: 1,8,28,56,70,56,28,8,1 / 256.
const float w0 = 0.00390625;
const float w1 = 0.03125;
const float w2 = 0.109375;
const float w3 = 0.21875;
const float w4 = 0.2734375;

void main() {
    vec2 dir = blur_direction;
    color = texture(input_texture, frag_tex_coord + dir * -4.0) * w0;
    color += texture(input_texture, frag_tex_coord + dir * -3.0) * w1;
    color += texture(input_texture, frag_tex_coord + dir * -2.0) * w2;
    color += texture(input_texture, frag_tex_coord + dir * -1.0) * w3;
    color += texture(input_texture, frag_tex_coord) * w4;
    color += texture(input_texture, frag_tex_coord + dir * 1.0) * w3;
    color += texture(input_texture, frag_tex_coord + dir * 2.0) * w2;
    color += texture(input_texture, frag_tex_coord + dir * 3.0) * w1;
    color += texture(input_texture, frag_tex_coord + dir * 4.0) * w0;
}