#pragma once
#include<cstdint>
#include "Instruction.h"
#include "Status.h"
#include "ALU.h"

//forward declaration: tells the compiler CPU exist without including CPU.h
class CPU;

class ControlUnit {
private:
    ALU alu;
public:
    StepResult execute(Instruction instr, CPU& cpu);
private:
    StepResult loadFromMemory(Instruction instr, CPU& cpu);
    StepResult loadImmediate(Instruction instr, CPU& cpu);
    StepResult store(Instruction instr, CPU& cpu);
    StepResult move(Instruction instr, CPU& cpu);
    StepResult addInt(Instruction instr, CPU& cpu);
    StepResult addFloat(Instruction instr, CPU& cpu);
    StepResult orOp(Instruction instr, CPU& cpu);
    StepResult andOp(Instruction instr, CPU& cpu);
    StepResult xorOp(Instruction instr, CPU& cpu);
    StepResult rotate(Instruction instr, CPU& cpu);
    StepResult jumpIfEqual(Instruction instr, CPU& cpu);
    StepResult haltOp(CPU& cpu);
};
