#include "../src/FileTape.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <chrono>

TEST(FileTapeTests, WriteAndRead) {
    TapeConfig config;

    std::string path = "tape_test.bin";

    {
        FileTape tape(path, config);

        tape.write(100);

        tape.shiftForward();

        tape.write(200);

        tape.rewind();

        int value;

        ASSERT_TRUE(tape.read(value));
        ASSERT_EQ(value, 100);

        tape.shiftForward();

        ASSERT_TRUE(tape.read(value));
        ASSERT_EQ(value, 200);
    }

    std::filesystem::remove(path);
}

TEST(FileTapeTests, RewindWorks) {
    TapeConfig config;

    std::string path = "rewind_test.bin";

    {
        FileTape tape(path, config);

        tape.write(55);

        tape.shiftForward();

        tape.write(77);

        tape.rewind();

        int value;

        ASSERT_TRUE(tape.read(value));
        ASSERT_EQ(value, 55);
    }

    std::filesystem::remove(path);
}

TEST(FileTapeTests, EndDetection) {
    TapeConfig config;

    std::string path = "end_test.bin";

    {
        FileTape tape(path, config);

        tape.write(1);

        ASSERT_FALSE(tape.isEnd());

        tape.shiftForward();

        ASSERT_TRUE(tape.isEnd());
    }

    std::filesystem::remove(path);
}

TEST(FileTapeTests, DelayWorks) {
    TapeConfig config;

    config.read_delay_ms = 50;

    std::string path = "delay_test.bin";

    {
        FileTape tape(path, config);

        tape.write(10);

        tape.rewind();

        int value;

        auto start =
            std::chrono::steady_clock::now();

        tape.read(value);

        auto end =
            std::chrono::steady_clock::now();

        auto elapsed =
            std::chrono::duration_cast<
                std::chrono::milliseconds
            >(end - start);

        ASSERT_GE(elapsed.count(), 50);
    }

    std::filesystem::remove(path);
}