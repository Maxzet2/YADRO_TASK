#include "../src/TapeConfig.h"

#include <gtest/gtest.h>

#include <fstream>
#include <filesystem>

TEST(TapeConfigTests, LoadConfig) {
    std::string path = "test_config.txt";

    {
        std::ofstream file(path);

        file << "read_delay_ms=10\n";
        file << "write_delay_ms=20\n";
        file << "shift_delay_ms=30\n";
        file << "rewind_delay_ms=40\n";
        file << "memory_limit_bytes=4096\n";
        file << "merge_ways=8\n";
    }

    TapeConfig config =
        TapeConfigLoader::load(path);

    ASSERT_EQ(config.read_delay_ms, 10);
    ASSERT_EQ(config.write_delay_ms, 20);
    ASSERT_EQ(config.shift_delay_ms, 30);
    ASSERT_EQ(config.rewind_delay_ms, 40);
    ASSERT_EQ(config.memory_limit_bytes, 4096);
    ASSERT_EQ(config.merge_ways, 8);

    std::filesystem::remove(path);
}