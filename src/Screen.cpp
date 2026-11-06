#include "Screen.h"

void Screen::writeByte(uint8_t value) {
    output += char(value);
}

void Screen::clear() {
    output.clear();
}

std::string Screen::getOutput() const {
    return output;
}
