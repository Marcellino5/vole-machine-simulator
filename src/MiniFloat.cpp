//This is the translator that converts 8 bit to float form
// float form is: (1 sign bit, 3 exponent bits, 4 mantissa bits)

#include "MiniFloat.h"
#include <cmath>

double MiniFloat::decode(uint8_t bits) {
    uint8_t sign = bits>>7 & 0x01; //take the sign (1)
    uint8_t exponentBits = bits>>4 & 0x07; //take the 3 bits as 7 = (111)
    uint8_t mantissaBits = bits & 0x0F; //take the 4 bits as F = (1111)

    //(-1)^sign * 2^(exp-4) * 0.mantissa

    if (mantissaBits == 0) return 0.0;

    int exponent = int(exponentBits) - 4; //range of exponent is from (-4 to 3)
    double mantissa = mantissaBits / 16.0; //because it has 4 bits
    // so in order to make it in the form 0.mantissa we divide by 2^4

    double value = std::pow(-1,sign) * std::pow(2,exponent) * mantissa;
    return value;
}

uint8_t MiniFloat::encode(double value) {
    if (value == 0.0) return 0x00;

    uint8_t sign;
    if (value>0) sign = 0;
    else {
        sign = 1;
        value *= -1;
    }
    int exponent = 0; //exponent is the number of times till value become less than 1
    while (value>=1.0) {
        value/=2;
        exponent++;
    }
    while (value<0.5) {
        value*=2;
        exponent--;
    }

    uint8_t exponentBits = uint8_t(exponent+4); //cast after adding bec it might be -ve

    uint8_t mantissaBits = uint8_t(value*16.0); //cast after multiplication to prevent truncation

    uint8_t bits = (sign*128) + (exponentBits*16) + mantissaBits;
    return bits;
}




