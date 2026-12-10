// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.
//
// Separable nine-tap ambient blur.

#version 450 core
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec2 frag_tex_coord;
layout(location = 0) out vec4 color;

layout(push_constant, std430) uniform DrawInfo {
    mat4 modelview_matrix;
    vec4 i_resolution;
    vec4 o_resolution;
    int screen_id_l;
    int screen_id_r;
    int layer;
    int reverse_interlaced;
    float fsr_sharpness;
    int source_orientation;
    vec4 source_rect;
    vec4 ambient_params;
    vec4 ambient_source_blur;
};

layout(set = 0, binding = 0) uniform sampler2D color_texture;

const float w0 = 0.00390625;
const float w1 = 0.03125;
const float w2 = 0.109375;
const float w3 = 0.21875;
const float w4 = 0.2734375;

void main() {
    vec2 dir = ambient_source_blur.zw;
    color = texture(color_texture, frag_tex_coord + dir * -4.0) * w0;
    color += texture(color_texture, frag_tex_coord + dir * -3.0) * w1;
    color += texture(color_texture, frag_tex_coord + dir * -2.0) * w2;
    color += texture(color_texture, frag_tex_coord + dir * -1.0) * w3;
    color += texture(color_texture, frag_tex_coord) * w4;
    color += texture(color_texture, frag_tex_coord + dir * 1.0) * w3;
    color += texture(color_texture, frag_tex_coord + dir * 2.0) * w2;
    color += texture(color_texture, frag_tex_coord + dir * 3.0) * w1;
    color += texture(color_texture, frag_tex_coord + dir * 4.0) * w0;
}