#include "Memory.h"

void Memory::clear() {
    cells.fill(0);
}

Memory::Memory() {
    clear();
}

uint8_t Memory::getCell(uint8_t address) const {
    return cells[address];
}

void Memory::setCell(uint8_t address, uint8_t value) {
    cells[address] = value;
}
