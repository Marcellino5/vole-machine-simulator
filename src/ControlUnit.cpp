#include "ControlUnit.h"
#include "CPU.h" //to access the cpu as its not included in the header

StepResult ControlUnit::execute(Instruction instr, CPU &cpu) {
    uint8_t op = instr.getOpcode();
    switch (op) {
        case 1: return loadFromMemory(instr,cpu);
        case 2: return loadImmediate(instr,cpu);
        case 3: return store(instr,cpu);
        case 4: return move(instr,cpu);
        case 5: return addInt(instr,cpu);
        case 6: return addFloat(instr,cpu);
        case 7: return orOp(instr,cpu);
        case 8: return andOp(instr,cpu);
        case 9: return xorOp(instr,cpu);
        case 10: return rotate(instr,cpu);
        case 11: return jumpIfEqual(instr,cpu);
        case 12: return haltOp(cpu);

            // Stepresult Struct data (Status,message)
        default: return {Status::INVALID_INSTRUCTION, "Unknown opcode encountered."};
    }
}

StepResult ControlUnit::loadFromMemory(Instruction instr, CPU &cpu) {
    uint8_t XY = instr.getXY();
    uint8_t R = instr.getR();
    uint8_t value = cpu.readMemory(XY);
    cpu.setRegister(R,value); //load to register
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::loadImmediate(Instruction instr, CPU &cpu) {
    uint8_t XY = instr.getXY();
    uint8_t R = instr.getR();
    cpu.setRegister(R,XY);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::store(Instruction instr, CPU &cpu) {
    uint8_t XY = instr.getXY();
    uint8_t R = instr.getR();
    uint8_t value = cpu.getRegister(R);
    cpu.writeMemory(XY,value);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::move(Instruction instr, CPU &cpu) {
    uint8_t R = instr.getS(); //third digit
    uint8_t S = instr.getT(); //last digit
    uint8_t value = cpu.getRegister(R);
    cpu.setRegister(S,value);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::addInt(Instruction instr, CPU &cpu) {
    uint8_t R = instr.getR();
    uint8_t S = instr.getS();
    uint8_t T = instr.getT();
    uint8_t value = alu.addTwosComplement(cpu.getRegister(S),cpu.getRegister(T));
    cpu.setRegister(R,value);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::addFloat(Instruction instr, CPU &cpu) {
    uint8_t R = instr.getR();
    uint8_t S = instr.getS();
    uint8_t T = instr.getT();
    uint8_t value = alu.addFloat(cpu.getRegister(S),cpu.getRegister(T));
    cpu.setRegister(R,value);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::orOp(Instruction instr, CPU &cpu) {
    uint8_t R = instr.getR();
    uint8_t S = instr.getS();
    uint8_t T = instr.getT();
    uint8_t value = alu.bitOr(cpu.getRegister(S),cpu.getRegister(T));
    cpu.setRegister(R,value);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::andOp(Instruction instr, CPU &cpu) {
    uint8_t R = instr.getR();
    uint8_t S = instr.getS();
    uint8_t T = instr.getT();
    uint8_t value = alu.bitAnd(cpu.getRegister(S),cpu.getRegister(T));
    cpu.setRegister(R,value);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::xorOp(Instruction instr, CPU &cpu) {
    uint8_t R = instr.getR();
    uint8_t S = instr.getS();
    uint8_t T = instr.getT();
    uint8_t value = alu.bitXor(cpu.getRegister(S),cpu.getRegister(T));
    cpu.setRegister(R,value);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::rotate(Instruction instr, CPU &cpu) {
    uint8_t R = instr.getR();
    uint8_t X = instr.getT();
    uint8_t value = alu.rotateRight(cpu.getRegister(R),X);
    cpu.setRegister(R,value);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::jumpIfEqual(Instruction instr, CPU &cpu) {
    uint8_t R = instr.getR();
    uint8_t XY = instr.getXY();
    if (cpu.getRegister(R)==cpu.getRegister(0)) cpu.setPC(XY);
    return {Status::OK, "Instruction executed successfully"};
}

StepResult ControlUnit::haltOp(CPU &cpu) {
    cpu.halt();
    return {Status::HALTED};
}
