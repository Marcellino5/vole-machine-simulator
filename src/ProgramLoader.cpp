#include "ProgramLoader.h"
#include "Instruction.h"


// 1. ParseLine
bool ProgramLoader::parseLine(const std::string& line,uint16_t& word) {
    // 0. Initializing a value variable to store the value of the line.
    uint16_t value = 0;

    // 1. trim line.
    std::string cleaned;
    for (int i = 0; i < line.size(); i++) {
        if (!std::isspace(line[i])) {
            cleaned.push_back(line[i]);
        }
    }

    // 2. check the length of the word (4 chars)
    if (cleaned.size() != 4) {
        return false;
    }

    // 3. loop through each char in the word (a 4-iterations loop).
    for (int i = 0; i < cleaned.size(); i++) {
        // let c = cleaned[i]
        char c = cleaned[i];
        uint16_t digitValue = 0;

        // 1. check if the char is a valid hex by isxdigit.
        if (!isxdigit(c)) {
            return false;
        }

        // 2. convert into numeric hex digit by the char math
        //    digitValue: '0' -> '9' = (c - '0'), 'A' -> 'F' = (c - 'A' + 10), and if lowercase, 'a' -> 'f' = (c - 'a' + 10);
        if (c >= '0' && c <= '9') {
            digitValue = c - '0';
        }
        else if (c >= 'A' && c <= 'F') {
            digitValue = c - 'A' + 10;
        }
        else if (c >= 'a' && c <= 'f') {
            digitValue = c - 'a' + 10;
        }

        // 3. update the value variable.
        //    the formula: value = (value * 16 + digitValue).
        value = (value * 16 + digitValue);
    }
    // 4. assign the updated value variable into the word ref. variable
    word = value;
    return true;
}

// 2. readAndValidate
StepResult ProgramLoader::readAndValidate(const std::string& filename, std::vector<uint16_t>& words) {
    // 1. Open the program file.
    std::ifstream file(filename);
    if (!file.is_open()) {
        return {Status::FILE_ERROR, "Error: Can not open file " + filename};
    }

    std::string line;
    int lineNum = 0;
    std::vector<uint16_t> validWords;

    // 2. Iterate through each line.
    while (std::getline(file, line)) {
        // 2.1. count line number
        lineNum++;

        //ADDED: ignore comments starting with ';'
        size_t commentPos = line.find(';');
            if (commentPos != std::string::npos) {
                line = line.substr(0,commentPos);
            }

        // 2.2. skip any empty line
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        // 2.3. call parseLine.
        uint16_t word = 0;
        if (!parseLine(line, word)) {
            // if error, return message; "Line 3: not a valid hex word".
            return {Status::PARSE_ERROR, "Line " + std::to_string(lineNum) + ": not a valid hex word"};
        }


        // 2.4. check if valid instruction by .isValid from Instruction class.
        Instruction instruction(word);
        if (!instruction.isValid()) {
            // if error, return message: "Line 3: invalid machine instruction".
            return {Status::INVALID_INSTRUCTION, "Line " + std::to_string(lineNum) + ": invalid machine instruction"};
        }

        // 2.5. otherwise push word into words.
        validWords.push_back(word);
    }

    // 3. check if words is empty, return error, an empty program.
    if (validWords.empty()) {
        return {Status::PARSE_ERROR, "Error: Program file is empty"};
    }

    // 4. return OK.
    words = validWords;
    return {Status::OK, "Program loaded successfully with " + std::to_string(validWords.size()) + " instructions."};
}

// 3. checkPlacement
Status ProgramLoader::checkPlacement(int startAddress,int wordCount) const {
    // 1. check range of the start address.
    if (startAddress < 0 || startAddress >= 256) {
        return Status::ADDRESS_OUT_OF_RANGE;
    }

    // 2. check that start address is an even number.
    if (startAddress % 2 != 0) {
        return Status::ADDRESS_ODD;
    }

    // 3. check for the long of the instruction regarding the memory.
    if ((startAddress + (2 * wordCount)) > 256) {
        return Status::PROGRAM_TOO_LARGE;
    }

    // 4. pass okay if all checks are good.
    return Status::OK;
}

// 4. commit
void ProgramLoader::commit(const std::vector<uint16_t>& words, int startAddress,Memory& memory) {
    // 1. Loop through each word in words.
    for (int i = 0; i < words.size(); i++) {

        // 2. Split into two bytes (2 hex digits each).
        uint8_t high = words[i] >> 8;
        uint8_t low = words[i] & 0xFF;

        // 3. Set into a memory cell.
        memory.setCell(startAddress + 2 * i, high);
        memory.setCell(startAddress + 2 * i + 1, low);
    }

}

// 5. load
StepResult ProgramLoader::load(const std::string& filename,int startAddress, Memory& memory) {
    // 1. Call readAndValidate.
    std::vector<uint16_t> words;
    StepResult readResult = readAndValidate(filename, words);
    if (readResult.status != Status::OK) {
        return readResult;
    }

    // 2. Call checkPlcement.
    Status placement = checkPlacement(startAddress, static_cast<int>(words.size()));
    if (placement != Status::OK) {
        switch (placement) {
            case Status::ADDRESS_OUT_OF_RANGE:
                return  {placement, "Error: start address is out of range!"};
            case Status::ADDRESS_ODD:
                return {placement, "Error: start address must be even!"};
            case Status::PROGRAM_TOO_LARGE:
                return {placement, "Error: program is too large to load!"};
            default:
                return {placement, "Error: invalid placement"};
        }
    }

    // 3. Call commit.
    commit(words, startAddress, memory);

    // 4. Return success.
    return readResult;
}
