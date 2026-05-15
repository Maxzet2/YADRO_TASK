#include "ExternalSorter.h"
#include "FileTape.h"

#include <algorithm>
#include <queue>
#include <filesystem>

struct HeapNode {
    int value;
    size_t tapeIndex;

    bool operator>(const HeapNode& other) const {
        return value > other.value;
    }
};

ExternalSorter::ExternalSorter(const TapeConfig& config)
    : config_(config) {

    std::filesystem::create_directories("./tmp");
}

std::vector<std::string> ExternalSorter::createInitialRuns(
    TapeInterface& input
) {
    std::vector<std::string> runs;

    size_t maxInts =
        config_.memory_limit_bytes / sizeof(int);

    if (maxInts == 0) {
        maxInts = 1;
    }

    while (!input.isEnd()) {
        std::vector<int> buffer;

        buffer.reserve(maxInts);

        int value;

        while (buffer.size() < maxInts && input.read(value)) {
            buffer.push_back(value);
            input.shiftForward();
        }

        if (buffer.empty()) {
            break;
        }

        std::sort(buffer.begin(), buffer.end());

        std::string runPath =
            "./tmp/run_" +
            std::to_string(tempCounter_++) +
            ".tmp";

        FileTape runTape(runPath, config_);

        for (size_t i = 0; i < buffer.size(); ++i) {
            runTape.write(buffer[i]);

            if (i + 1 < buffer.size()) {
                runTape.shiftForward();
            }
        }

        runs.push_back(runPath);
    }

    return runs;
}

std::string ExternalSorter::mergeGroup(
    const std::vector<std::string>& group,
    int index
) {
    std::string outputPath =
        "./tmp/merge_" +
        std::to_string(index) +
        "_" +
        std::to_string(tempCounter_++) +
        ".tmp";

    std::vector<std::unique_ptr<FileTape>> tapes;

    for (const auto& path : group) {
        tapes.push_back(
            std::make_unique<FileTape>(path, config_)
        );
    }

    FileTape outputTape(outputPath, config_);

    std::priority_queue<
        HeapNode,
        std::vector<HeapNode>,
        std::greater<>
    > heap;

    for (size_t i = 0; i < tapes.size(); ++i) {
        int value;

        if (tapes[i]->read(value)) {
            heap.push({ value, i });
        }
    }

    bool first = true;

    while (!heap.empty()) {
        auto node = heap.top();
        heap.pop();

        if (!first) {
            outputTape.shiftForward();
        }

        first = false;

        outputTape.write(node.value);

        tapes[node.tapeIndex]->shiftForward();

        int nextValue;

        if (tapes[node.tapeIndex]->read(nextValue)) {
            heap.push({ nextValue, node.tapeIndex });
        }
    }

    return outputPath;
}

void ExternalSorter::copyTape(
    TapeInterface& from,
    TapeInterface& to
) {
    from.rewind();
    to.rewind();

    int value;
    bool first = true;

    while (from.read(value)) {
        if (!first) {
            to.shiftForward();
        }

        first = false;

        to.write(value);

        from.shiftForward();
    }
}

void ExternalSorter::sort(
    TapeInterface& input,
    TapeInterface& output
) {
    input.rewind();

    auto runs = createInitialRuns(input);

    while (runs.size() > 1) {
        std::vector<std::string> newRuns;

        for (size_t i = 0; i < runs.size(); i += config_.merge_ways) {
            size_t end =
                std::min(
                    i + config_.merge_ways,
                    runs.size()
                );

            std::vector<std::string> group(
                runs.begin() + i,
                runs.begin() + end
            );

            newRuns.push_back(
                mergeGroup(group, static_cast<int>(i))
            );

            for (const auto& file : group) {
                std::filesystem::remove(file);
            }
        }

        runs = std::move(newRuns);
    }

    if (runs.empty()) {
        return;
    }

    FileTape resultTape(runs[0], config_);

    copyTape(resultTape, output);

    std::filesystem::remove(runs[0]);
}