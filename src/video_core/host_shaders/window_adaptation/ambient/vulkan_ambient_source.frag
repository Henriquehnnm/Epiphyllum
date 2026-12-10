// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.
//
// Ambient background source: samples only the top screen, applying a
// Cover crop and mapping the rotated 3DS framebuffer into screen space.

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
    vec2 screen = frag_tex_coord;
    screen = 0.5 + (screen - 0.5) * ambient_source_blur.xy;
    screen = 0.5 + (screen - 0.5) / ambient_params.z;
    color = texture(color_texture, MapToSource(screen));
}