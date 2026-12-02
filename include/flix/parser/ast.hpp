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

    enum class OperandType
    {
        String,
        Identifier,
        Integer
    };

    struct Instruction
    {
        InstructionType type;
        OperandType operandType;
        std::string argument;
        int line;
    };

    struct Program
    {
        std::string entryPoint;
        std::vector<Instruction> instructions;
    };
}
