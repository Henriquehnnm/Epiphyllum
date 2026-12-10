// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.
//
// Temporal smoothing of the ambient background.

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

layout(set = 0, binding = 0) uniform sampler2D previous_texture;
layout(set = 0, binding = 1) uniform sampler2D current_texture;

void main() {
    vec4 current = texture(current_texture, frag_tex_coord);
    vec4 previous = texture(previous_texture, frag_tex_coord);
    color = mix(current, previous, ambient_params.w);
}