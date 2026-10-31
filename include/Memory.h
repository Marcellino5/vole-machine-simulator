#pragma once
#include <array>
#include <cstdint>

class Memory {
private:
    std::array<uint8_t,256> cells;

public:
    Memory(); //CAREFULL I ADDED THIS IT WAS NOT IN THE DESIGN
    // you can use it to initialize the array with zeroes in the .cpp file

    uint8_t getCell(uint8_t address) const;
    void setCell(uint8_t address,uint8_t value);
    void clear();
};