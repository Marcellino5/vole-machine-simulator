#include "VoleMachine.h"
using namespace std;

VoleMachine::VoleMachine() : cpu(memory, screen) {}

StepResult VoleMachine::loadProgramFile(const std::string &filename, int startAddress)
{
    if (startAddress < 0 || startAddress > 255)
    {
        return {Status::ADDRESS_OUT_OF_RANGE, "Start address out of range"};
    }
    cpu.setPC(startAddress);
    StepResult result = loader.load(filename, static_cast<uint8_t>(startAddress), memory);
    return result;
}

StepResult VoleMachine::setRegister(int index, int value)
{
    if (index < 0 || index > 15)
    {
        return {Status::INVALID_REGISTER, "Invalid register index"};
    }
    if (value < 0 || value > 255)
    {
        return {Status::INVALID_VALUE, "Invalid value for register"};
    }
    cpu.setRegister(static_cast<uint8_t>(index), static_cast<uint8_t>(value));
    return {Status::OK, ""};
}
StepResult VoleMachine::setMemoryCell(int address, int value)
{
    if (address < 0 || address > 255)
    {
        return {Status::ADDRESS_OUT_OF_RANGE, "Address out of range"};
    }
    if (value < 0 || value > 255)
    {
        return {Status::INVALID_VALUE, "Invalid value for memory cell"};
    }
    memory.setCell(static_cast<uint8_t>(address), static_cast<uint8_t>(value));
    return {Status::OK, ""};
}
StepResult VoleMachine::runAll(int maxSteps)
{
    int steps = 0;
    while (!cpu.isHalted() && steps < maxSteps)
    {
        StepResult result = cpu.step();
        if (!result.isOk())
        {
            return result;
        }
        steps++;
    }
    if (steps >= maxSteps)
    {
        return {Status::STEP_LIMIT_REACHED, "Step limit reached"};
    }
    return {Status::OK, ""};
}
StepResult VoleMachine::step()
{
    if (cpu.isHalted())
    {
        return {Status::HALTED, "CPU is halted"};
    }
    StepResult result = cpu.step();
    return result;
}
void VoleMachine::resetCPU()
{
    cpu.reset();
}
void VoleMachine::resetAll()
{
    cpu.reset();
    memory.clear();
    screen.clear();
}
bool VoleMachine::isHalted() const
{
    return cpu.isHalted();
}
MachineSnapshot VoleMachine::getSnapshot() const
{
    MachineSnapshot snapshot;
    for (int i = 0; i < 16; ++i)
    {
        snapshot.registers[i] = cpu.getRegister(i);
    }
    for (int i = 0; i < 256; ++i)
    {
        snapshot.memory[i] = memory.getCell(i);
    }
    snapshot.screenOutput = screen.getOutput();
    snapshot.programCounter = cpu.getPC();
    snapshot.instructionRegister = cpu.getIR().getRaw();
    snapshot.halted = cpu.isHalted();
    return snapshot;
}