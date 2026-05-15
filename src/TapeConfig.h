#pragma once

#include <string>

struct TapeConfig {
    int read_delay_ms = 0;
    int write_delay_ms = 0;
    int shift_delay_ms = 0;
    int rewind_delay_ms = 0;

    size_t memory_limit_bytes = 1024 * 1024;
    size_t merge_ways = 4;
};

class TapeConfigLoader {
public:
    static TapeConfig load(const std::string& path);
};