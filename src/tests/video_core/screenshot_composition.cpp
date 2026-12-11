// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <catch2/catch_test_macros.hpp>

namespace {

/**
 * Backends acelerados cuja renderização de screenshot deve compor a mesma
 * imagem da apresentação.
 *
 * A captura é uma renderização adicional da composição filtrada, não um caminho
 * paralelo. Se um backend passar a compor a captura fora de `DrawScreens`, ou se
 * `DrawScreens` deixar de aplicar a adaptação de janela e o fundo ambiente, as
 * capturas deixam de refletir os filtros e o fundo exibidos.
 *
 * Cada entrada traz as funções de captura que devem compor via `DrawScreens`, os
 * marcadores de estado próprio da janela capturada e os marcadores que
 * identificam a composição compartilhada naquele backend.
 */
struct RendererCompositionMarkers {
    std::string source_path;
    std::vector<std::string> screenshot_signatures;
    std::vector<std::string> screenshot_markers;
    std::vector<std::string> markers;
};

const std::vector<RendererCompositionMarkers> screenshot_renderers{
    {
        .source_path = "src/video_core/renderer_opengl/renderer_opengl.cpp",
        .screenshot_signatures = {"::RenderScreenshot("},
        .screenshot_markers = {"screenshot_is_secondary", "secondary_ambient", "main_ambient",
                               "active_ambient = old_ambient"},
        .markers = {"active_ambient->Render(", "DrawTopScreen(", "DrawBottomScreen("},
    },
    {
        .source_path = "src/video_core/renderer_vulkan/renderer_vulkan.cpp",
        .screenshot_signatures = {"::RenderScreenshotWithStagingCopy(",
                                  "::TryRenderScreenshotWithHostMemory("},
        .screenshot_markers = {},
        .markers = {"PrepareAmbientBackground(", "DrawAmbientBackground("},
    },
};

bool ReadSourceFile(const std::string& relative_path, std::string& contents) {
    std::ifstream file{std::string{EPIPHYLLUM_SOURCE_DIR} + "/" + relative_path};
    if (!file.is_open()) {
        return false;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    contents = buffer.str();
    return true;
}

/// Returns the body of a function, relying on the clang-format convention of
/// placing closing braces at column zero.
std::string FunctionBody(const std::string& contents, const std::string& signature) {
    const std::size_t start = contents.find(signature);
    if (start == std::string::npos) {
        return {};
    }
    const std::size_t body_start = contents.find('{', start);
    if (body_start == std::string::npos) {
        return {};
    }
    const std::size_t end = contents.find("\n}\n", body_start);
    if (end == std::string::npos) {
        return {};
    }
    return contents.substr(body_start, end - body_start);
}

/// Returns the shared presentation composition of a renderer, whose signature
/// differs between the OpenGL and Vulkan backends.
std::string DrawScreensBody(const std::string& contents) {
    std::string body = FunctionBody(contents, "::DrawScreens(const Layout");
    if (body.empty()) {
        body = FunctionBody(contents, "::DrawScreens(Frame* frame");
    }
    return body;
}

} // Anonymous namespace

TEST_CASE("Screenshot rendering shares the presentation composition", "[video_core][screenshot]") {
    for (const RendererCompositionMarkers& renderer : screenshot_renderers) {
        INFO(renderer.source_path);

        std::string contents;
        REQUIRE(ReadSourceFile(renderer.source_path, contents));

        for (const std::string& signature : renderer.screenshot_signatures) {
            INFO(signature);
            const std::string screenshot_body = FunctionBody(contents, signature);
            REQUIRE_FALSE(screenshot_body.empty());
            // The capture must be an additional composition, never a parallel
            // path that could diverge from the presented image.
            REQUIRE(screenshot_body.find("DrawScreens(") != std::string::npos);

            for (const std::string& marker : renderer.screenshot_markers) {
                INFO(marker);
                // The captured window's own state must drive the composition
                // and be restored afterwards.
                REQUIRE(screenshot_body.find(marker) != std::string::npos);
            }
        }

        const std::string screens_body = DrawScreensBody(contents);
        REQUIRE_FALSE(screens_body.empty());

        for (const std::string& marker : renderer.markers) {
            INFO(marker);
            // The shared composition must own the window adaptation and the
            // ambient background, so neither stage can be dropped from the
            // captured image alone.
            REQUIRE(screens_body.find(marker) != std::string::npos);
        }
    }
}
