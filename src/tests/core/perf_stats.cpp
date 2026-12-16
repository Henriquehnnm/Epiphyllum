// Copyright 2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <catch2/catch_test_macros.hpp>
#include "common/file_util.h"
#include "common/settings.h"
#include "core/perf_stats.h"

namespace {

/// Redirects the log directory to a temporary directory for the test.
///
/// Only the log directory is changed: PerfStats reads it at destruction, and
/// changing the whole user directory would depend on SetUserPath updating every
/// derived path, which it currently does not.
class ScopedLogDirectory {
public:
    ScopedLogDirectory() {
        previous_log_directory = FileUtil::GetUserPath(FileUtil::UserPath::LogDir);
        // The restore target must exist for UpdateUserPath to accept it.
        FileUtil::CreateFullPath(previous_log_directory);

        const auto unique_id = std::chrono::steady_clock::now().time_since_epoch().count();
        temporary_path = std::filesystem::temp_directory_path() /
                         ("epiphyllum-perf-stats-" + std::to_string(unique_id));
        // CreateFullPath does not create the last component of the path, so use the standard
        // library here; UpdateUserPath rejects paths that are not an existing directory.
        std::error_code error;
        std::filesystem::create_directories(temporary_path, error);
        if (error) {
            throw std::runtime_error("failed to create the temporary log directory");
        }
        FileUtil::UpdateUserPath(FileUtil::UserPath::LogDir, temporary_path.string());
        if (!std::filesystem::equivalent(LogDirectory(), temporary_path)) {
            throw std::runtime_error("failed to redirect the log directory");
        }
    }

    ~ScopedLogDirectory() {
        FileUtil::UpdateUserPath(FileUtil::UserPath::LogDir, previous_log_directory);
        std::error_code error;
        std::filesystem::remove_all(temporary_path, error);
    }

    std::filesystem::path LogDirectory() const {
        return FileUtil::GetUserPath(FileUtil::UserPath::LogDir);
    }

private:
    std::string previous_log_directory;
    std::filesystem::path temporary_path;
};

/// Enables frame-time recording for the duration of the test.
class ScopedFrameTimeRecording {
public:
    ScopedFrameTimeRecording() : previous_value{Settings::values.record_frame_times} {
        Settings::values.record_frame_times = true;
    }

    ~ScopedFrameTimeRecording() {
        Settings::values.record_frame_times = previous_value;
    }

private:
    bool previous_value;
};

std::vector<std::filesystem::path> FindFrameTimeCsvs(const std::filesystem::path& directory) {
    std::vector<std::filesystem::path> csv_files;
    std::error_code error;
    for (const auto& entry : std::filesystem::directory_iterator(directory, error)) {
        if (entry.is_regular_file() && entry.path().extension() == ".csv") {
            csv_files.push_back(entry.path());
        }
    }
    return csv_files;
}

void RunFrames(Core::PerfStats& stats, int frame_count) {
    for (int frame = 0; frame < frame_count; ++frame) {
        stats.BeginSystemFrame();
        stats.EndSystemFrame();
    }
}

} // namespace

TEST_CASE("PerfStats skips the CSV for a session shorter than the warmup", "[core][perf_stats]") {
    ScopedLogDirectory log_directory;
    ScopedFrameTimeRecording recording;

    {
        Core::PerfStats stats{0x0004000000062300};
        RunFrames(stats, 4);
    }

    REQUIRE(FindFrameTimeCsvs(log_directory.LogDirectory()).empty());
}

TEST_CASE("PerfStats writes frame times after the warmup frames", "[core][perf_stats]") {
    ScopedLogDirectory log_directory;
    ScopedFrameTimeRecording recording;

    {
        Core::PerfStats stats{0x0004000000062300};
        RunFrames(stats, 10);
    }

    const auto csv_files = FindFrameTimeCsvs(log_directory.LogDirectory());
    REQUIRE(csv_files.size() == 1);

    std::ifstream csv_file{csv_files.front()};
    REQUIRE(csv_file.is_open());

    std::vector<double> frame_times;
    std::string line;
    while (std::getline(csv_file, line)) {
        REQUIRE_FALSE(line.empty());
        frame_times.push_back(std::stod(line));
    }

    // The first five frames are deliberately excluded as warmup.
    REQUIRE(frame_times.size() == 5);
    for (const double frame_time : frame_times) {
        REQUIRE(frame_time > 0.0);
    }
}
