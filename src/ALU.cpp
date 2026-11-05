#include "ALU.h"

uint8_t ALU::bitOr(uint8_t a,uint8_t b) {
    return a|b;
}

uint8_t ALU::bitAnd(uint8_t a, uint8_t b) {
    return a&b;
}

uint8_t ALU::bitXor(uint8_t a, uint8_t b) {
    return a^b;
}

uint8_t ALU::addTwosComplement(uint8_t a, uint8_t b) {
    return a+b;
}

uint8_t ALU::rotateRight(uint8_t value, uint8_t times) {
    //safety: you cant rotate 8 bits or more
    times%=8;
    return ((value>>times)|(value<<(8-times)));
    //left shift then right shift the bits that you throw away in the left shift
    //then or as you want to add them to the right
}

uint8_t ALU::addFloat(uint8_t a, uint8_t b) {
    double newA = MiniFloat::decode(a); //convert to float
    double newB = MiniFloat::decode(a); //convert to float
    double sum = newA + newB;
    return MiniFloat::encode(sum); //back to uint_8
}

