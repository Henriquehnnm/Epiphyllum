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

TEST_CASE("Window adaptation reuses intermediate targets across alternating sizes",
          "[video_core][window_adaptation]") {
    std::string header;
    REQUIRE(ReadSourceFile("src/video_core/renderer_opengl/renderer_opengl.h", header));
    // Two live sizes cover the main window and the video dump target without
    // forcing a reallocation when the two alternate every frame.
    REQUIRE(Contains(header, "MAX_TARGETS = 2"));

    std::string contents;
    REQUIRE(ReadSourceFile("src/video_core/renderer_opengl/renderer_opengl.cpp", contents));

    const std::string cache_get = FunctionBody(contents, "AdaptationTargetCache::Get(");
    REQUIRE_FALSE(cache_get.empty());
    // A cache hit returns the target matching both dimensions and only updates
    // its LRU stamp. EnsureSize is reached exclusively on a miss.
    REQUIRE(Contains(cache_get, "targets[i].width == width && targets[i].height == height"));
    REQUIRE(Contains(cache_get, "last_used[i] = ++clock"));
    REQUIRE(Contains(cache_get, "targets[index].EnsureSize("));

    const std::string ensure_size = FunctionBody(contents, "AdaptationTarget::EnsureSize(");
    REQUIRE_FALSE(ensure_size.empty());
    // Reusing the same dimensions must not release or recreate the texture.
    REQUIRE(
        Contains(ensure_size, "texture.handle != 0 && width == new_width && height == new_height"));
}

TEST_CASE("Ambient blur keeps its resources when the layout size is unchanged",
          "[video_core][ambient_blur]") {
    std::string contents;
    REQUIRE(ReadSourceFile("src/video_core/renderer_opengl/ambient_blur.cpp", contents));

    const std::string configure = FunctionBody(contents, "AmbientBlur::Configure(");
    REQUIRE_FALSE(configure.empty());
    // The dumper and the window can alternate sizes; an unchanged size must be
    // a no-op so history and textures survive the alternation.
    REQUIRE(Contains(configure, "valid && width == new_width && height == new_height"));
}
