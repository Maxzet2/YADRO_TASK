#pragma once

class TapeInterface {
public:
    virtual ~TapeInterface() = default;

    virtual bool read(int& value) = 0;

    virtual void write(int value) = 0;

    virtual void shiftForward() = 0;

    virtual void shiftBackward() = 0;

    virtual void rewind() = 0;

    virtual bool isEnd() const = 0;
};