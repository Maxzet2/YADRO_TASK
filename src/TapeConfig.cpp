#include "TapeConfig.h"

#include <fstream>
#include <sstream>
#include <unordered_map>

TapeConfig TapeConfigLoader::load(const std::string& path) {
    TapeConfig config;

    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open config file: " + path);
    }

    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        auto commentPos = line.find('#');

        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }

        auto pos = line.find('=');

        if (pos == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        if (key == "read_delay_ms") {
            config.read_delay_ms = std::stoi(value);
        }
        else if (key == "write_delay_ms") {
            config.write_delay_ms = std::stoi(value);
        }
        else if (key == "shift_delay_ms") {
            config.shift_delay_ms = std::stoi(value);
        }
        else if (key == "rewind_delay_ms") {
            config.rewind_delay_ms = std::stoi(value);
        }
        else if (key == "memory_limit_bytes") {
            config.memory_limit_bytes = std::stoull(value);
        }
        else if (key == "merge_ways") {
            config.merge_ways = std::stoull(value);
        }
    }

    return config;
}