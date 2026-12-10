// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.
//
// Final ambient background presented behind the emulated screens.

//? #version 430 core

precision highp float;
precision highp int;

layout(location = 0) in vec2 frag_tex_coord;
layout(location = 0) out vec4 color;

layout(binding = 0) uniform sampler2D ambient_texture;
uniform float ambient_dim;
uniform float ambient_saturation;

void main() {
    vec4 ambient = texture(ambient_texture, frag_tex_coord);
    float luma = dot(ambient.rgb, vec3(0.2126, 0.7152, 0.0722));
    vec3 desaturated = mix(vec3(luma), ambient.rgb, ambient_saturation);
    color = vec4(desaturated * ambient_dim, 1.0);
}