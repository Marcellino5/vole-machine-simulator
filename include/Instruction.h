#pragma once
#include <cstdint>
#include <string>
using namespace std;

class Instruction
{
private:
    uint16_t raw;

public:
    Instruction(uint16_t raw);
    Instruction(const string &hexstr);
    bool isValid() const;
    uint8_t getOpcode() const;
    uint8_t getR() const;
    uint8_t getS() const;
    uint8_t getT() const;
    uint8_t getXY() const;
    uint16_t getRaw() const;
};