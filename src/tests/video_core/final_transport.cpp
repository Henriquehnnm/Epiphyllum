// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <fstream>
#include <sstream>
#include <string>
#include <catch2/catch_test_macros.hpp>

namespace {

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

bool Contains(const std::string& contents, const std::string& marker) {
    return contents.find(marker) != std::string::npos;
}

} // Anonymous namespace

TEST_CASE("Final transport presents the composed image without refiltering",
          "[video_core][transport]") {
    SECTION("OpenGL mailbox blit uses a fixed linear policy") {
        std::string contents;
        REQUIRE(ReadSourceFile("src/video_core/renderer_opengl/renderer_opengl.cpp", contents));

        const std::string transport = FunctionBody(contents, "::TryPresent(");
        REQUIRE_FALSE(transport.empty());
        // The mailbox transport only copies the composed frame. Linear is a
        // fixed policy for transient scaling, not the user's filter.
        REQUIRE(Contains(transport, "glBlitFramebuffer("));
        REQUIRE(Contains(transport, "GL_LINEAR"));
        REQUIRE(Contains(transport, "frame->width"));
        REQUIRE(Contains(transport, "layout.width"));
        REQUIRE_FALSE(Contains(transport, "window_adaptation_filter"));
        REQUIRE_FALSE(Contains(transport, "TryDrawAdaptedScreen"));
        REQUIRE_FALSE(Contains(transport, "DrawScreens("));
    }

    SECTION("Vulkan swapchain transport uses a fixed linear policy") {
        std::string contents;
        REQUIRE(ReadSourceFile("src/video_core/renderer_vulkan/vk_present_window.cpp", contents));

        const std::string transport = FunctionBody(contents, "::CopyToSwapchain(");
        REQUIRE_FALSE(transport.empty());
        REQUIRE(Contains(transport, "vk::Filter::eLinear"));
        REQUIRE(Contains(transport, "MakeImageBlit("));
        REQUIRE(Contains(transport, "copyImage("));
        REQUIRE(Contains(transport, "frame->width"));
        REQUIRE_FALSE(Contains(transport, "window_adaptation_filter"));
        REQUIRE_FALSE(Contains(transport, "PrepareDraw"));
        REQUIRE_FALSE(Contains(transport, "DrawScreens("));
    }

    SECTION("Vulkan recreates the swapchain at the composed frame size") {
        std::string contents;
        REQUIRE(ReadSourceFile("src/video_core/renderer_vulkan/vk_present_window.cpp", contents));

        const std::string transport = FunctionBody(contents, "::CopyToSwapchain(");
        REQUIRE_FALSE(transport.empty());
        // A stable swapchain matches the frame, making the final blit 1:1.
        REQUIRE(Contains(transport, "swapchain.Create(frame->width, frame->height"));
    }
}
