#include "../include/Instruction.h"
#include <iostream>
#include <sstream>
using namespace std;

Instruction::Instruction(uint16_t raw) : raw(raw) {};
Instruction::Instruction(const string &hexstr)
{
    stringstream convert;
    convert << hex << hexstr;
    uint16_t val;
    if (convert >> val)
    {
        raw = val;
    }
    else
    {
        raw = 0;
    }
}
uint8_t Instruction::getOpcode() const
{
    return static_cast<uint8_t>((raw >> 12) & 0x0f);
}
uint8_t Instruction::getR() const
{
    return static_cast<uint8_t>((raw >> 8) & 0x0f);
}
uint8_t Instruction::getS() const
{
    return static_cast<uint8_t>((raw >> 4) & 0x0f);
}
uint8_t Instruction::getT() const
{
    return static_cast<uint8_t>(raw & 0x0f);
}
uint8_t Instruction::getXY() const
{
    return static_cast<uint8_t>(raw & 0xff);
}
bool Instruction::isValid() const
{
    uint8_t op = getOpcode();
    switch (op)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        return true;
    case 12:
        return (raw == 0xc000);
    default:
        return false;
    }
}
uint16_t Instruction::getRaw() const
{
    return raw;
}
