#pragma once
#include <array>
#include <string>
#include <cstdint>

struct MachineSnapshot {
    std::array<uint8_t,16> registers;
    std::array<uint8_t,256> memory;
    std::string screenOutput;
    uint8_t programCounter;
    uint16_t instructionRegister;
    bool halted;
};