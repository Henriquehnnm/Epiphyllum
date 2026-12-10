// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.
//
// Final ambient background presented behind the emulated screens.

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

layout(set = 0, binding = 0) uniform sampler2D ambient_texture;

void main() {
    vec4 ambient = texture(ambient_texture, frag_tex_coord);
    float luma = dot(ambient.rgb, vec3(0.2126, 0.7152, 0.0722));
    vec3 desaturated = mix(vec3(luma), ambient.rgb, ambient_params.y);
    color = vec4(desaturated * ambient_params.x, 1.0);
}