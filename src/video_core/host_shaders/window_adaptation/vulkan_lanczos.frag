// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv2 or any later version
// Refer to the misc/licenses/gplv2.txt file included.

#version 450 core
#extension GL_ARB_separate_shader_objects : enable

layout (location = 0) in vec2 frag_tex_coord;
layout (location = 0) out vec4 color;

// The layout matches vulkan_present.vert so the same push constant range can be reused.
layout (push_constant, std140) uniform DrawInfo {
    mat4 modelview_matrix;
    vec4 i_resolution;
    vec4 o_resolution;
    int screen_id_l;
    int screen_id_r;
    int layer;
};

layout (set = 0, binding = 0) uniform sampler2D color_texture;

const float PI = 3.14159265358979323846;

float Sinc(float x) {
    if (abs(x) < 1e-6) {
        return 1.0;
    }
    float pi_x = PI * x;
    return sin(pi_x) / pi_x;
}

// Lanczos windowed sinc with support radius 3.
float LanczosWeight(float x) {
    x = abs(x);
    if (x >= 3.0) {
        return 0.0;
    }
    return Sinc(x) * Sinc(x / 3.0);
}

void main() {
    ivec2 size = textureSize(color_texture, 0);
    ivec2 max_coord = size - ivec2(1);

    vec2 position = frag_tex_coord * vec2(size) - 0.5;
    vec2 base = floor(position);
    vec2 fraction = position - base;

    vec4 sum = vec4(0.0);
    float total = 0.0;
    for (int y = -2; y <= 3; ++y) {
        float weight_y = LanczosWeight(float(y) - fraction.y);
        int texel_y = clamp(int(base.y) + y, 0, max_coord.y);
        for (int x = -2; x <= 3; ++x) {
            float weight_x = LanczosWeight(float(x) - fraction.x);
            int texel_x = clamp(int(base.x) + x, 0, max_coord.x);
            float weight = weight_x * weight_y;
            sum += texelFetch(color_texture, ivec2(texel_x, texel_y), 0) * weight;
            total += weight;
        }
    }

    color = total != 0.0 ? sum / total
                         : texelFetch(color_texture, clamp(ivec2(base), ivec2(0), max_coord), 0);
}
