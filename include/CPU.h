#pragma once
#include <array>
#include <cstdint>
#include "Memory.h"
#include "Screen.h"
#include "ControlUnit.h"
#include "Status.h"
#include "Instruction.h"

class CPU
{
private:
    std::array<uint8_t, 16> registers;
    uint8_t programCounter;
    Instruction instructionRegister;
    bool halted;
    Memory &memory;
    Screen &screen;
    ControlUnit controlUnit;

public:
    static const uint8_t SCREEN_ADDRESS = 0xFF;

    CPU(Memory &memory, Screen &screen);
    StepResult step();
    uint8_t readMemory(uint8_t address) const;
    void writeMemory(uint8_t address, uint8_t value);
    uint8_t getRegister(uint8_t index) const;
    void setRegister(uint8_t index, uint8_t value);
    uint8_t getPC() const;
    void setPC(uint8_t value);
    Instruction getIR() const;
    void halt();
    bool isHalted() const;
    void reset();

private:
    uint16_t fetch();
};