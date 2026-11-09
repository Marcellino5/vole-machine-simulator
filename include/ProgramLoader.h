#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <fstream>
#include "Memory.h"
#include "Status.h"

class ProgramLoader {
public:
    StepResult load(const std::string& filename, int startAddress, Memory& memory);

private:
    StepResult readAndValidate(const std::string& filename, std::vector<uint16_t>& words);
    bool parseLine(const std::string& line,uint16_t& word);
    Status checkPlacement(int startAddress,int wordCount) const;
    void commit(const std::vector<uint16_t>& words, int startAddress,Memory& memory);
};