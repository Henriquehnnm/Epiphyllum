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
};

layout(set = 0, binding = 0) uniform sampler2D color_texture;

AF4 FsrEasuRF(AF2 p) {
    return textureGather(color_texture, p, 0);
}
AF4 FsrEasuGF(AF2 p) {
    return textureGather(color_texture, p, 1);
}
AF4 FsrEasuBF(AF2 p) {
    return textureGather(color_texture, p, 2);
}

void main() {
    AF2 input_size = AF2(textureSize(color_texture, 0));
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
