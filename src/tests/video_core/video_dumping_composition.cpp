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

TEST_CASE("Video dumping composes the presentation frame", "[video_core][video_dumping]") {
    std::string contents;
    REQUIRE(ReadSourceFile("src/video_core/renderer_opengl/renderer_opengl.cpp", contents));

    const std::string mailbox_body = FunctionBody(contents, "::RenderToMailbox(");
    REQUIRE_FALSE(mailbox_body.empty());
    // The dumper must compose through the same path as the presentation.
    REQUIRE(Contains(mailbox_body, "DrawScreens("));
    // Its ambient state must be independent from the presented windows, so the
    // temporal history is not advanced twice and textures are not reallocated
    // when the dump layout differs from the window layout.
    REQUIRE(Contains(mailbox_body, "dump_ambient"));
    REQUIRE(Contains(mailbox_body, "frame_dumper.mailbox"));

    const std::string swap_body = FunctionBody(contents, "::SwapBuffers(");
    REQUIRE_FALSE(swap_body.empty());
    REQUIRE(Contains(swap_body, "frame_dumper.GetLayout()"));
    REQUIRE(Contains(swap_body, "frame_dumper.mailbox"));

    std::string screens_body = FunctionBody(contents, "::DrawScreens(const Layout");
    if (screens_body.empty()) {
        screens_body = FunctionBody(contents, "::DrawScreens(Frame* frame");
    }
    REQUIRE_FALSE(screens_body.empty());
    REQUIRE(Contains(screens_body, "active_ambient->Render("));
    REQUIRE(Contains(screens_body, "DrawTopScreen("));
    REQUIRE(Contains(screens_body, "DrawBottomScreen("));
}

TEST_CASE("Video dumping reads the composed frame without rescaling",
          "[video_core][video_dumping]") {
    SECTION("FrameDumperOpenGL reads the composed image directly") {
        std::string contents;
        REQUIRE(ReadSourceFile("src/video_core/renderer_opengl/frame_dumper_opengl.cpp", contents));

        const std::string present_body = FunctionBody(contents, "::PresentLoop(");
        REQUIRE_FALSE(present_body.empty());
        REQUIRE(Contains(present_body, "glReadPixels("));
        REQUIRE(Contains(present_body, "GL_BGRA"));
        REQUIRE(Contains(present_body, "GL_UNSIGNED_INT_8_8_8_8_REV"));
        // A blit here would scale the composed image a second time.
        REQUIRE_FALSE(Contains(present_body, "glBlitFramebuffer"));
    }

    SECTION("The dumped frame format stays BGRA with a 4-byte stride") {
        std::string backend;
        REQUIRE(ReadSourceFile("src/core/dumping/backend.cpp", backend));
        REQUIRE(Contains(backend, "width * 4"));

        std::string ffmpeg;
        REQUIRE(ReadSourceFile("src/core/dumping/ffmpeg_backend.h", ffmpeg));
        REQUIRE(Contains(ffmpeg, "AV_PIX_FMT_BGRA"));
    }
}
