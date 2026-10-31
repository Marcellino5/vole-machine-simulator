#pragma once
#include <cstdint>

class MiniFloat {
public:
    static double decode(uint8_t bits);
    static uint8_t encode(double value);

    //ADDED STATIC HERE FOR USING FUNCTIONS FREELY WITHOUT OBJECTS
};