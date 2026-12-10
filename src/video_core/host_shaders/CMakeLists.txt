#Copyright Citra Emulator Project / Azahar Emulator Project
#Licensed under GPLv2 or any later version
#Refer to the license.txt file included.

set(SHADER_FILES format_reinterpreter / d24s8_to_rgba8.frag format_reinterpreter /
    d24s8_to_rgba8_ms.frag format_reinterpreter / color16_reinterpret.frag format_reinterpreter /
    vulkan_d24s8_to_rgba8.comp format_reinterpreter /
    vulkan_d24s8_to_rgba8_ms.comp texture_filtering / bicubic.frag texture_filtering /
    refine.frag texture_filtering / scale_force.frag texture_filtering /
    xbrz_freescale.frag texture_filtering / mmpx.frag texture_filtering /
    x_gradient.frag texture_filtering /
    y_gradient.frag full_screen_triangle.vert opengl_present.frag opengl_present
        .vert opengl_present_anaglyph.frag opengl_present_interlaced.frag vulkan_depth_to_buffer
        .comp vulkan_present.frag vulkan_present.vert vulkan_present_anaglyph
        .frag vulkan_present_interlaced.frag vulkan_blit_depth_stencil.frag vulkan_cursor
        .frag vulkan_cursor.vert window_adaptation /
    ambient / ambient.vert window_adaptation / ambient /
    opengl_ambient_source.frag window_adaptation / ambient /
    opengl_ambient_blur.frag window_adaptation / ambient /
    opengl_ambient_temporal.frag window_adaptation / ambient /
    opengl_ambient_background.frag window_adaptation / opengl_bicubic.frag window_adaptation /
    opengl_lanczos.frag window_adaptation / vulkan_bicubic.frag window_adaptation /
    vulkan_lanczos.frag)

    set(SHADER_INCLUDE ${CMAKE_CURRENT_BINARY_DIR} /
        include) set(SHADER_DIR ${SHADER_INCLUDE} / video_core /
                     host_shaders) set(HOST_SHADERS_INCLUDE ${SHADER_INCLUDE} PARENT_SCOPE)

        set(INPUT_FILE ${CMAKE_CURRENT_SOURCE_DIR} /
            source_shader.h.in) set(HEADER_GENERATOR ${CMAKE_CURRENT_SOURCE_DIR} /
                                    StringShaderHeader.cmake)

#FSR shaders embed the official headers verbatim.The wrappers are staged with
#the vendored source concatenated at configure time so the runtime shader
#compilers receive a single self - contained source string.
            set(FSR1_SOURCE_DIR ${CMAKE_SOURCE_DIR} / externals / fidelityfx -
                fsr1) if (NOT EXISTS ${FSR1_SOURCE_DIR} / ffx_a.h OR NOT EXISTS ${FSR1_SOURCE_DIR} /
                          ffx_fsr1.h) message(FATAL_ERROR
                                              "Vendored FidelityFX FSR 1 headers are missing")
                endif() file(READ ${FSR1_SOURCE_DIR} /
                             ffx_a.h FSR1_A_SOURCE) file(READ ${FSR1_SOURCE_DIR} /
                                                         ffx_fsr1.h FSR1_FSR_SOURCE)
#GLSL ES rejects assigning the inferred int literal 0 to uint constants.
#Apply the minimal literal suffix in the generated shader only; the vendored
#headers stay byte - for - byte identical to upstream.
                    string(
                        REPLACE
                        "con3[2]=con3[3]=0;"
                        "con3[2]=con3[3]=0u;" FSR1_FSR_SOURCE
                        "${FSR1_FSR_SOURCE}") string(REPLACE
                                                     "con[2]=0;"
                                                     "con[2]=0u;" FSR1_FSR_SOURCE
                                                     "${FSR1_FSR_SOURCE}") string(REPLACE
                                                                                  "con[3]=0;"
                                                                                  "con[3]="
                                                                                  "0u"
                                                                                  ";" FSR1_FSR_SOURCE
                                                                                  "${FSR1_FSR_"
                                                                                  "SOURCE}")

                        set(FSR1_SHADER_FILES window_adaptation /
                            opengl_fsr_easu.frag window_adaptation /
                            opengl_fsr_rcas.frag window_adaptation /
                            opengl_fsr_fallback.frag window_adaptation /
                            vulkan_fsr_easu.frag window_adaptation /
                            vulkan_fsr_rcas.frag window_adaptation / vulkan_fsr_fallback.frag)

                            set(FSR1_GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR} /
                                generated_shaders) file(MAKE_DIRECTORY ${FSR1_GENERATED_DIR} /
                                                        window_adaptation)
                                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${
                                                 FSR1_SOURCE_DIR} /
                                             ffx_a.h ${FSR1_SOURCE_DIR} / ffx_fsr1.h)

                                    foreach (FILENAME IN ITEMS ${FSR1_SHADER_FILES}) set_property(
                                        DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${
                                            CMAKE_CURRENT_SOURCE_DIR} /
                                        ${FILENAME}) file(READ ${CMAKE_CURRENT_SOURCE_DIR} /
                                                          ${FILENAME} FSR1_WRAPPER_SOURCE)
                                        string(
                                            REPLACE
                                            "// FSR1_VENDOR_HEADERS"
                                            "${FSR1_A_SOURCE}\n${FSR1_FSR_"
                                            "SOURCE}" FSR1_GENERATED_SOURCE
                                            "${FSR1_WRAPPER_SOURCE}") file(WRITE ${
                                                                               FSR1_GENERATED_DIR} /
                                                                           $ {
                                                                               FILENAME
                                                                           } "${FSR1_GENERATED_"
                                                                             "SOURCE}") endforeach()

                                            foreach (FILENAME IN ITEMS ${SHADER_FILES}) string(
                                                REPLACE
                                                "."
                                                "_" SHADER_NAME ${
                                                    FILENAME}) set(SOURCE_FILE ${
                                                                       CMAKE_CURRENT_SOURCE_DIR} /
                                                                   ${FILENAME}) set(SOURCE_HEADER_FILE
                                                                                        ${SHADER_DIR} /
                                                                                    ${SHADER_NAME}
                                                                                        .h)
                                                add_custom_command(
                                                    OUTPUT ${SOURCE_HEADER_FILE} COMMAND ${
                                                        CMAKE_COMMAND} -
                                                    P ${HEADER_GENERATOR} ${SOURCE_FILE} ${
                                                        SOURCE_HEADER_FILE} ${
                                                        INPUT_FILE} MAIN_DEPENDENCY ${
                                                        SOURCE_FILE} DEPENDS ${INPUT_FILE}
#HEADER_GENERATOR should be included here but msbuild seems to assume it's always modified
                                                    ) set(SHADER_HEADERS ${SHADER_HEADERS} ${
                                                    SOURCE_HEADER_FILE}) endforeach()

                                                    foreach (FILENAME IN ITEMS ${
                                                        FSR1_SHADER_FILES}) string(REPLACE
                                                                                   "."
                                                                                   "_" SHADER_NAME
                                                                                       ${FILENAME})
                                                        set(SOURCE_FILE ${FSR1_GENERATED_DIR} /
                                                            ${FILENAME}) set(SOURCE_HEADER_FILE ${
                                                                                 SHADER_DIR} /
                                                                             ${SHADER_NAME}.h)
                                                            add_custom_command(
                                                                OUTPUT ${
                                                                    SOURCE_HEADER_FILE} COMMAND ${
                                                                    CMAKE_COMMAND} -
                                                                P ${HEADER_GENERATOR} ${
                                                                    SOURCE_FILE} ${
                                                                    SOURCE_HEADER_FILE} ${
                                                                    INPUT_FILE} MAIN_DEPENDENCY ${
                                                                    SOURCE_FILE} DEPENDS ${
                                                                    INPUT_FILE} ${FSR1_SOURCE_DIR} /
                                                                    ffx_a.h ${FSR1_SOURCE_DIR} /
                                                                    ffx_fsr1
                                                                        .h) set(SHADER_HEADERS ${
                                                                SHADER_HEADERS} ${
                                                                SOURCE_HEADER_FILE}) endforeach()

                                                                set(SHADER_SOURCES ${SHADER_FILES}) list(
                                                                    APPEND SHADER_SOURCES
                                                                        ${FSR1_SHADER_FILES})
                                                                    list(APPEND SHADER_SOURCES ${
                                                                        GLSL_INCLUDES})

                                                                        add_custom_target(
                                                                            host_shaders DEPENDS ${
                                                                                SHADER_HEADERS} SOURCES
                                                                                ${SHADER_SOURCES})
