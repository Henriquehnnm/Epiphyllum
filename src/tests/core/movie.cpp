// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <chrono>
#include <cstring>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>
#include <catch2/catch_test_macros.hpp>
#include "common/file_util.h"
#include "core/core.h"
#include "core/hle/service/hid/hid.h"
#include "core/hle/service/ir/extra_hid.h"
#include "core/hle/service/ir/ir_rst.h"
#include "core/movie.h"

namespace {

/// Size of the recorded controller state, mirrored from movie.cpp.
constexpr std::size_t CONTROLLER_STATE_SIZE = 7;

void AppendU16(std::vector<u8>& buffer, std::size_t offset, u16 value) {
    buffer[offset] = static_cast<u8>(value & 0xFF);
    buffer[offset + 1] = static_cast<u8>(value >> 8);
}

void AppendU64(std::vector<u8>& buffer, std::size_t offset, u64 value) {
    for (std::size_t i = 0; i < sizeof(u64); ++i) {
        buffer[offset + i] = static_cast<u8>((value >> (8 * i)) & 0xFF);
    }
}

/// Builds a CTM header with the layout of movie.cpp, leaving the revision empty so the
/// validation only warns about it.
std::vector<u8> BuildHeader(u64 program_id, u64 input_count) {
    std::vector<u8> header(256, 0);
    header[0] = 'C';
    header[1] = 'T';
    header[2] = 'M';
    header[3] = 0x1B;
    AppendU64(header, 4, program_id);
    // revision: offset 12, 20 bytes, left zeroed
    // clock_init_time: offset 32, left zeroed
    // id: offset 40, left zeroed
    // author: offset 48, 32 bytes, left zeroed
    // rerecord_count: offset 80, left zeroed
    AppendU64(header, 84, input_count);
    // timing_base_ticks: offset 92, left zeroed
    return header;
}

/// Appends a recorded pad state to the movie stream.
void AppendPad(std::vector<u8>& input, u16 hex, s16 circle_pad_x, s16 circle_pad_y) {
    std::vector<u8> state(CONTROLLER_STATE_SIZE, 0);
    state[0] = static_cast<u8>(Core::ControllerStateType::PadAndCircle);
    AppendU16(state, 1, hex);
    state[3] = static_cast<u8>(circle_pad_x & 0xFF);
    state[4] = static_cast<u8>(circle_pad_x >> 8);
    state[5] = static_cast<u8>(circle_pad_y & 0xFF);
    state[6] = static_cast<u8>(circle_pad_y >> 8);
    input.insert(input.end(), state.begin(), state.end());
}

/// Appends a recorded state of another type, to simulate guest-driven device polling.
void AppendOtherState(std::vector<u8>& input, Core::ControllerStateType type) {
    std::vector<u8> state(CONTROLLER_STATE_SIZE, 0);
    state[0] = static_cast<u8>(type);
    input.insert(input.end(), state.begin(), state.end());
}

class TemporaryMovieDirectory {
public:
    TemporaryMovieDirectory() {
        const auto unique_id = std::chrono::steady_clock::now().time_since_epoch().count();
        path = std::filesystem::temp_directory_path() /
               ("epiphyllum-movie-" + std::to_string(unique_id));
        std::error_code error;
        std::filesystem::create_directories(path, error);
        if (error) {
            throw std::runtime_error("failed to create the temporary movie directory");
        }
    }

    ~TemporaryMovieDirectory() {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }

    std::string WriteMovie(const std::vector<u8>& input, u64 input_count) {
        const std::string file = (path / "movie.ctm").string();
        FileUtil::IOFile movie(file, "wb");
        REQUIRE(movie.IsGood());
        const std::vector<u8> header = BuildHeader(0x000400000F700100, input_count);
        movie.WriteBytes(header.data(), header.size());
        movie.WriteBytes(input.data(), input.size());
        return file;
    }

private:
    std::filesystem::path path;
};

} // Anonymous namespace

TEST_CASE("movie.PlaybackKeepsPadAlignedAcrossDevicePolling", "[core][movie]") {
    Core::System system;
    Core::Movie movie{system};

    // Two pad entries, each followed by an entry recorded from guest-driven polling.
    std::vector<u8> input;
    AppendPad(input, 0x0001, 10, -20);
    AppendOtherState(input, Core::ControllerStateType::ExtraHidResponse);
    AppendPad(input, 0x0002, -30, 40);
    AppendOtherState(input, Core::ControllerStateType::ExtraHidResponse);

    TemporaryMovieDirectory directory;
    const std::string file = directory.WriteMovie(input, 2);

    movie.StartPlayback(file);
    REQUIRE(movie.GetPlayMode() == Core::Movie::PlayMode::Playing);

    bool finished = false;
    movie.SetPlaybackCompletionCallback([&finished] { finished = true; });

    // Playback polls the pad callback every emulated frame, but the emulated program only
    // asks for the extra HID response on the second frame. The pad entries must still be
    // consumed in the recorded order.
    Service::HID::PadState first{};
    s16 circle_x{};
    s16 circle_y{};
    movie.HandlePadAndCircleStatus(first, circle_x, circle_y);
    CHECK(first.hex == 0x0001);
    CHECK(circle_x == 10);
    CHECK(circle_y == -20);

    Service::HID::PadState second{};
    circle_x = 0;
    circle_y = 0;
    movie.HandlePadAndCircleStatus(second, circle_x, circle_y);
    CHECK(second.hex == 0x0002);
    CHECK(circle_x == -30);
    CHECK(circle_y == 40);
    CHECK(!finished);

    // A device poll still consumes its own entry when it is the next one.
    Service::IR::ExtraHIDResponse response{};
    movie.HandleExtraHidResponse(response);
    CHECK(response.c_stick.c_stick_x.Value() == 0);

    // The stream is exhausted; playback finishes and the callback runs.
    CHECK(finished);
    CHECK(movie.GetPlayMode() == Core::Movie::PlayMode::MovieFinished);
}

TEST_CASE("movie.DevicePollWithoutRecordedStateKeepsPreviousValue", "[core][movie]") {
    Core::System system;
    Core::Movie movie{system};

    std::vector<u8> input;
    AppendPad(input, 0x0001, 0, 0);

    TemporaryMovieDirectory directory;
    const std::string file = directory.WriteMovie(input, 1);

    movie.StartPlayback(file);
    REQUIRE(movie.GetPlayMode() == Core::Movie::PlayMode::Playing);

    // No touch entry was recorded: the poll must not consume the pad entry and must leave
    // the previous touch state untouched.
    Service::HID::TouchDataEntry touch{};
    touch.x = 12;
    touch.y = 34;
    touch.valid.Assign(1);
    movie.HandleTouchStatus(touch);
    CHECK(touch.x == 12);
    CHECK(touch.y == 34);
    CHECK(touch.valid.Value() == 1);

    // The pad stream is still intact.
    Service::HID::PadState state{};
    s16 circle_x{};
    s16 circle_y{};
    movie.HandlePadAndCircleStatus(state, circle_x, circle_y);
    CHECK(state.hex == 0x0001);
}

TEST_CASE("movie.PlaybackOfMatchedCadenceIsUnchanged", "[core][movie]") {
    Core::System system;
    Core::Movie movie{system};

    // Ideal recording: every frame is followed by exactly one device poll.
    std::vector<u8> input;
    AppendPad(input, 0x0101, 5, 5);
    AppendOtherState(input, Core::ControllerStateType::IrRst);
    AppendPad(input, 0x0202, 6, 6);
    AppendOtherState(input, Core::ControllerStateType::IrRst);

    TemporaryMovieDirectory directory;
    const std::string file = directory.WriteMovie(input, 2);

    movie.StartPlayback(file);
    REQUIRE(movie.GetPlayMode() == Core::Movie::PlayMode::Playing);

    Service::HID::PadState first{};
    s16 circle_x{};
    s16 circle_y{};
    movie.HandlePadAndCircleStatus(first, circle_x, circle_y);
    CHECK(first.hex == 0x0101);
    CHECK(circle_x == 5);
    CHECK(circle_y == 5);

    Service::IR::PadState ir_state{};
    s16 c_stick_x{};
    s16 c_stick_y{};
    movie.HandleIrRst(ir_state, c_stick_x, c_stick_y);
    CHECK(c_stick_x == 0);
    CHECK(c_stick_y == 0);

    Service::HID::PadState second{};
    movie.HandlePadAndCircleStatus(second, circle_x, circle_y);
    CHECK(second.hex == 0x0202);
    CHECK(circle_x == 6);
    CHECK(circle_y == 6);

    movie.HandleIrRst(ir_state, c_stick_x, c_stick_y);
    CHECK(c_stick_x == 0);
    CHECK(c_stick_y == 0);
}