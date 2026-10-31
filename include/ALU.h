#pragma once
#include<cstdint>
#include "MiniFloat.h"

class ALU {
public:
    uint8_t addTwosComplement(uint8_t a,uint8_t b);
    uint8_t addFloat(uint8_t a,uint8_t b);
    uint8_t bitOr(uint8_t a,uint8_t b);
    uint8_t bitAnd(uint8_t a,uint8_t b);
    uint8_t bitXor(uint8_t a,uint8_t b);
    uint8_t rotateRight(uint8_t value,uint8_t times);
};
