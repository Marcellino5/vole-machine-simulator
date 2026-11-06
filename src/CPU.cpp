#include "CPU.h"
#include <iostream>
using namespace std;

Instruction CPU::getIR() const
{
    return instructionRegister;
}

uint8_t CPU::readMemory(uint8_t address) const
{
    return memory.getCell(address);
}

void CPU::writeMemory(uint8_t address, uint8_t value)
{
    if (address==0xFF) screen.writeByte(value); //screen output feature
    else memory.setCell(address, value);
}

void CPU::setRegister(uint8_t index, uint8_t value)
{
    if (index < registers.size())
    {
        registers[index] = value;
    }
    else
    {
        cerr << "Error: Register index out of bounds." << endl;
    }
}

uint8_t CPU::getRegister(uint8_t index) const
{
    if (index < registers.size())
    {
        return registers[index];
    }
    else
    {
        cerr << "Error: Register index out of bounds." << endl;
        return 0;
    }
}

CPU::CPU(Memory &memory, Screen &screen) : memory(memory), screen(screen), programCounter(0), halted(false), instructionRegister(0)
{
    registers.fill(0);
}

void CPU::halt()
{
    halted = true;
}

bool CPU::isHalted() const
{
    return halted;
}

void CPU::reset()
{
    registers.fill(0);
    programCounter = 0;
    halted = false;
    instructionRegister = Instruction(0);
}

uint16_t CPU::fetch()
{
    uint8_t highByte = memory.getCell(programCounter);
    uint8_t lowByte = memory.getCell(programCounter + 1);
    return (static_cast<uint16_t>(highByte) << 8) | lowByte;
}

uint8_t CPU::getPC() const
{
    return programCounter;
}

void CPU::setPC(uint8_t value)
{
    programCounter = value;
}

StepResult CPU::step()
{
    if (halted)
    {
        return {Status::HALTED, "CPU is halted."};
    }

    uint16_t rawInstruction = fetch();
    instructionRegister = Instruction(rawInstruction);

    if (!instructionRegister.isValid())
    {
        return {Status::INVALID_INSTRUCTION, "Invalid instruction encountered."};
    }

    programCounter += 2;

    //let control unit handle execution
    //use *this so control unit takes this specific cpu
    return controlUnit.execute(instructionRegister,*this);
}