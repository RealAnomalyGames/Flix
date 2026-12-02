#pragma once

#include <string>
#include <vector>

namespace flix
{
    enum class InstructionType
    {
        Out,
        Outln,
        Exit
    };

    struct Instruction
    {
        InstructionType type;
        std::string argument;
        int line;
    };

    struct Program
    {
        std::string entryPoint;
        std::vector<Instruction> instructions;
    };
}
