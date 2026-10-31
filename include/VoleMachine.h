#pragma once
#include <string>
#include "Memory.h"
#include "Screen.h"
#include "CPU.h"
#include "ProgramLoader.h"
#include "Status.h"
#include "MachineSnapshot.h"

class VoleMachine {
private:
    Memory memory;
    Screen screen;
    CPU cpu;
    ProgramLoader loader;

public:
    static const int MAX_STEPS = 10000;

    VoleMachine(); //added this to prevent compilation error
    StepResult loadProgramFile(const std::string& filename,int startAddress);
    StepResult setRegister(int index,int value);
    StepResult setMemoryCell(int address,int value);
    StepResult step();
    StepResult runAll(int maxSteps = MAX_STEPS);
    MachineSnapshot getSnapshot() const;
    bool isHalted() const;
    void resetCPU();
    void resetAll();
};