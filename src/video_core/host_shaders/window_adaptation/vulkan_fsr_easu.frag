// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv2 or any later version
// Refer to the misc/licenses/gplv2.txt file included.
//
// EASU stage of AMD FidelityFX Super Resolution 1.
// Derived from the vendored upstream source in externals/fidelityfx-fsr1/.

#version 450 core
#extension GL_ARB_separate_shader_objects : enable

#define A_GPU 1
#define A_GLSL 1
#define FSR_EASU_F 1

// FSR1_VENDOR_HEADERS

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
};

layout(set = 0, binding = 0) uniform sampler2D color_texture;

// Source rectangle in screen-space UV coordinates (left, top, right, bottom)
// and the orientation of the 3DS displays. Emulated framebuffers are stored
// rotated 90 degrees, so screen-aligned sampling must be mapped into the
// source texture orientation.
vec2 MapToSource(vec2 screen) {
    const float left = source_rect.x;
    const float top = source_rect.y;
    const float right = source_rect.z;
    const float bottom = source_rect.w;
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

// Logical input size in screen-aligned pixels, derived from the source
// rectangle and the layout orientation.
vec2 LogicalInputSize() {
    const vec2 texel_size = vec2(textureSize(color_texture, 0));
    const float horizontal_extent = abs(source_rect.z - source_rect.x);
    const float vertical_extent = abs(source_rect.w - source_rect.y);
    if (source_orientation == 1 || source_orientation == 3) {
        // Portrait: the horizontal axis is the texture's first axis.
        return vec2(vertical_extent * texel_size.x, horizontal_extent * texel_size.y);
    }
    return vec2(horizontal_extent * texel_size.y, vertical_extent * texel_size.x);
}

AF4 FsrEasuRF(AF2 p) {
    return textureGather(color_texture, MapToSource(p), 0);
}
AF4 FsrEasuGF(AF2 p) {
    return textureGather(color_texture, MapToSource(p), 1);
}
AF4 FsrEasuBF(AF2 p) {
    return textureGather(color_texture, MapToSource(p), 2);
}

void main() {
    AF2 input_size = AF2(LogicalInputSize());
    AF2 output_size = AF2(o_resolution.xy);
    AU2 position = AU2(ivec2(gl_FragCoord.xy));

    AU4 con0;
    AU4 con1;
    AU4 con2;
    AU4 con3;
    FsrEasuCon(con0, con1, con2, con3, input_size.x, input_size.y, input_size.x,
               input_size.y, output_size.x, output_size.y);

    AF3 result;
    FsrEasuF(result, position, con0, con1, con2, con3);
    color = AF4(result, 1.0);
}