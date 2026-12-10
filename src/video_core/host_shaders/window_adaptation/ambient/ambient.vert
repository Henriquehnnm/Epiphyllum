// SPDX-FileCopyrightText: Copyright 2026 Epiphyllum Emulator contributors
// SPDX-License-Identifier: GPL-2.0-or-later

//? #version 430 core

layout(location = 0) out vec2 frag_tex_coord;

void main() {
    const vec2 position = vec2(gl_VertexID == 1 ? 3.0 : -1.0,
                               gl_VertexID == 2 ? 3.0 : -1.0);
    gl_Position = vec4(position, 0.0, 1.0);
    frag_tex_coord = position * 0.5 + 0.5;
}