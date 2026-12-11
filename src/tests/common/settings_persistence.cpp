// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <catch2/catch_test_macros.hpp>

namespace {

/// Settings introduced by Epiphyllum on top of the upstream Azahar settings.
///
/// Every one of them has to be registered in `QtConfig` for reading and for
/// writing. A setting that is only assigned in `Settings::values` works during
/// the session, but its value is silently discarded when the emulator is closed
/// and reopened, because the persistent configuration file is never told about
/// it.
const std::vector<std::string> fork_settings{
    "window_adaptation_filter", "fsr_sharpness",         "ambient_blur",
    "ambient_blur_dim",         "ambient_blur_temporal",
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

} // Anonymous namespace

TEST_CASE("Fork settings survive a restart through QtConfig", "[common][settings]") {
    std::string config_cpp;
    REQUIRE(ReadSourceFile("src/citra_qt/configuration/config.cpp", config_cpp));

    const std::string read_body = FunctionBody(config_cpp, "void QtConfig::ReadLayoutValues()");
    const std::string write_body = FunctionBody(config_cpp, "void QtConfig::SaveLayoutValues()");
    REQUIRE_FALSE(read_body.empty());
    REQUIRE_FALSE(write_body.empty());

    for (const std::string& setting : fork_settings) {
        const std::string reference = "Settings::values." + setting;
        INFO(setting);
        REQUIRE(read_body.find(reference) != std::string::npos);
        REQUIRE(write_body.find(reference) != std::string::npos);
    }
}