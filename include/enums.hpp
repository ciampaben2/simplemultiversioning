#pragma once

#include <cstdint>

// codes returned from main
namespace MainExitCode {
    enum MainExitCode : std::int8_t {
        Success = 0,

        InvalidArgs = 2,
        CouldNotReadConfigFile,
        CouldNotParseConfigFile,
        CouldNotCompile,
        CouldNotWriteOutput,
        CouldNotChangeDir,
    };
}

// codes returned from file I/O functions
enum class FileErrCode : std::int8_t {
    Success = 0,
    DoesNotExist,
    FileTooLarge,
    CouldNotOpen,
    CouldNotRead,
    CouldNotWrite,
    CouldNotClose,
    CouldNotCheckPath,
    CouldNotCheckSize,
};

// codes returned from any other function
using ErrCode = std::int8_t;