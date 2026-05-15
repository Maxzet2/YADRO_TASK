#include "FileTape.h"

#include <thread>
#include <chrono>
#include <filesystem>

FileTape::FileTape(const std::string& path, const TapeConfig& config)
    : path_(path), config_(config) {

    if (!std::filesystem::exists(path)) {
        std::ofstream create(path, std::ios::binary);
        create.close();
    }

    file_.open(
        path,
        std::ios::binary |
        std::ios::in |
        std::ios::out
    );

    if (!file_.is_open()) {
        throw std::runtime_error("Cannot open tape file: " + path);
    }
}

FileTape::~FileTape() {
    file_.close();
}

void FileTape::applyDelay(int ms) const {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

bool FileTape::read(int& value) {
    applyDelay(config_.read_delay_ms);

    file_.clear();

    file_.seekg(currentPosition_);

    file_.read(reinterpret_cast<char*>(&value), sizeof(int));

    return file_.gcount() == sizeof(int);
}

void FileTape::write(int value) {
    applyDelay(config_.write_delay_ms);

    file_.clear();

    file_.seekp(currentPosition_);

    file_.write(reinterpret_cast<const char*>(&value), sizeof(int));

    file_.flush();
}

void FileTape::shiftForward() {
    applyDelay(config_.shift_delay_ms);

    currentPosition_ += sizeof(int);
}

void FileTape::shiftBackward() {
    applyDelay(config_.shift_delay_ms);

    if (currentPosition_ >= static_cast<std::streampos>(sizeof(int))) {
        currentPosition_ -= sizeof(int);
    }
}

void FileTape::rewind() {
    applyDelay(config_.rewind_delay_ms);

    currentPosition_ = 0;
}

bool FileTape::isEnd() const {
    auto size = std::filesystem::file_size(path_);

    return currentPosition_ >= static_cast<std::streampos>(size);
}