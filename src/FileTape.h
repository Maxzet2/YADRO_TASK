#pragma once

#include "TapeInterface.h"
#include "TapeConfig.h"

#include <fstream>
#include <string>

class FileTape : public TapeInterface {
public:
    FileTape(const std::string& path, const TapeConfig& config);

    ~FileTape();

    bool read(int& value) override;

    void write(int value) override;

    void shiftForward() override;

    void shiftBackward() override;

    void rewind() override;

    bool isEnd() const override;

private:
    void applyDelay(int ms) const;

private:
    std::fstream file_;
    std::string path_;
    TapeConfig config_;

    std::streampos currentPosition_ = 0;
};