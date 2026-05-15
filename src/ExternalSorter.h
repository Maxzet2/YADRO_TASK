#pragma once

#include "TapeInterface.h"
#include "TapeConfig.h"

#include <string>
#include <vector>

class ExternalSorter {
public:
    explicit ExternalSorter(const TapeConfig& config);

    void sort(TapeInterface& input, TapeInterface& output);

private:
    std::vector<std::string> createInitialRuns(TapeInterface& input);

    std::string mergeGroup(const std::vector<std::string>& group, int index);

    void copyTape(TapeInterface& from, TapeInterface& to);

private:
    TapeConfig config_;

    int tempCounter_ = 0;
};