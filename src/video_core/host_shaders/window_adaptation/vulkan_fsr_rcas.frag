// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv2 or any later version
// Refer to the misc/licenses/gplv2.txt file included.
//
// RCAS stage of AMD FidelityFX Super Resolution 1.
// Derived from the vendored upstream source in externals/fidelityfx-fsr1/.

#version 450 core
#extension GL_ARB_separate_shader_objects : enable

#define A_GPU 1
#define A_GLSL 1
#define FSR_RCAS_F 1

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
};

layout(set = 0, binding = 0) uniform sampler2D color_texture;

AF4 FsrRcasLoadF(ASU2 p) {
    ASU2 max_coord = ASU2(textureSize(color_texture, 0)) - ASU2(1);
    return texelFetch(color_texture, clamp(ASU2(p), ASU2(0), max_coord), 0);
}

void FsrRcasInputF(inout AF1 r, inout AF1 g, inout AF1 b) {}

void main() {
    AU4 con;
    FsrRcasCon(con, fsr_sharpness);

    AF1 r;
    AF1 g;
    AF1 b;
    FsrRcasF(r, g, b, AU2(ivec2(gl_FragCoord.xy)), con);
    color = AF4(r, g, b, 1.0);
}
