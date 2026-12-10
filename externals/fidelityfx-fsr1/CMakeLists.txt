# Copyright 2026 Citra Emulator Project / Azahar Emulator Project
# Licensed under GPLv3 or any later version
# Refer to the LICENSE.txt file included.

# Header-only vendored source. The host shader build concatenates the official
# GLSL headers into the FSR adaptation shaders.
add_library(fidelityfx-fsr1 INTERFACE)
target_include_directories(fidelityfx-fsr1 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_disable_warnings(fidelityfx-fsr1)
