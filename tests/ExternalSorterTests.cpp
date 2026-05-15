#include "../src/ExternalSorter.h"
#include "../src/FileTape.h"

#include "TestUtils.h"

#include <gtest/gtest.h>

#include <algorithm>

TEST(ExternalSorterTests, SmallDataSort) {
    TapeConfig config;

    config.memory_limit_bytes = 1024;

    std::string input = "small_input.bin";
    std::string output = "small_output.bin";

    std::vector<int> data = {
        5, 1, 9, 3
    };

    TestUtils::writeTape(input, data, config);

    FileTape inputTape(input, config);
    FileTape outputTape(output, config);

    ExternalSorter sorter(config);

    sorter.sort(inputTape, outputTape);

    auto result =
        TestUtils::readTape(output, config);

    ASSERT_TRUE(
        std::is_sorted(
            result.begin(),
            result.end()
        )
    );

    ASSERT_EQ(result.size(), data.size());

    TestUtils::removeFile(input);
    TestUtils::removeFile(output);
}

TEST(ExternalSorterTests, MultipleRunsSort) {
    TapeConfig config;

    config.memory_limit_bytes =
        sizeof(int) * 2;

    config.merge_ways = 2;

    std::string input = "multi_input.bin";
    std::string output = "multi_output.bin";

    std::vector<int> data = {
        9, 7, 5, 3, 1,
        2, 4, 6, 8, 0
    };

    TestUtils::writeTape(input, data, config);

    FileTape inputTape(input, config);
    FileTape outputTape(output, config);

    ExternalSorter sorter(config);

    sorter.sort(inputTape, outputTape);

    auto result =
        TestUtils::readTape(output, config);

    ASSERT_TRUE(
        std::is_sorted(
            result.begin(),
            result.end()
        )
    );

    ASSERT_EQ(result.size(), data.size());

    TestUtils::removeFile(input);
    TestUtils::removeFile(output);
}

TEST(ExternalSorterTests, EmptyInput) {
    TapeConfig config;

    std::string input = "empty_input.bin";
    std::string output = "empty_output.bin";

    {
        std::ofstream file(input, std::ios::binary);
    }

    FileTape inputTape(input, config);
    FileTape outputTape(output, config);

    ExternalSorter sorter(config);

    sorter.sort(inputTape, outputTape);

    auto result =
        TestUtils::readTape(output, config);

    ASSERT_TRUE(result.empty());

    TestUtils::removeFile(input);
    TestUtils::removeFile(output);
}