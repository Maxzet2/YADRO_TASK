#pragma once

#include "../src/FileTape.h"

#include <vector>
#include <filesystem>

namespace TestUtils {

inline void writeTape(
    const std::string& path,
    const std::vector<int>& data,
    const TapeConfig& config
) {
    FileTape tape(path, config);

    for (size_t i = 0; i < data.size(); ++i) {
        tape.write(data[i]);

        if (i + 1 < data.size()) {
            tape.shiftForward();
        }
    }
}

inline std::vector<int> readTape(
    const std::string& path,
    const TapeConfig& config
) {
    FileTape tape(path, config);

    std::vector<int> result;

    int value;

    while (tape.read(value)) {
        result.push_back(value);
        tape.shiftForward();
    }

    return result;
}

inline void removeFile(const std::string& path) {
    if (std::filesystem::exists(path)) {
        std::filesystem::remove(path);
    }
}

}