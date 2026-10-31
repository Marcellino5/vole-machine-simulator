#pragma once
#include <string>

enum class Status {
    OK,
    HALTED,
    INVALID_INSTRUCTION,
    PC_OUT_OF_RANGE,
    STEP_LIMIT_REACHED,
    INVALID_REGISTER,
    INVALID_VALUE,
    ADDRESS_OUT_OF_RANGE,
    ADDRESS_ODD,
    PROGRAM_TOO_LARGE,
    FILE_ERROR,
    PARSE_ERROR
};

//runmode is here!!
enum class RunMode {
    STEP,
    ALL
};

struct StepResult {
    Status status;
    std::string message;

    bool isOk() const {
        //implemented this
        return status == Status::OK;
    }
};
