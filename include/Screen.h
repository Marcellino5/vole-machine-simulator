#pragma once
#include <string>
#include <cstdint>

class Screen {
private:
    std::string output;

public:
    void writeByte(uint8_t value);
    void clear();
    std::string getOutput() const;
};