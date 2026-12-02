#pragma once

#include "flix/parser/ast.hpp"

#include <string>
#include <vector>

namespace flix
{
    namespace compiler
    {
        enum class IROperation
        {
            Print,
            PrintLine,
            Exit
        };

        enum class IROperandType
        {
            String,
            Identifier,
            Integer
        };

        struct IRInstruction
        {
            IROperation operation;
            IROperandType operandType;
            std::string argument;
            int line;
        };

        struct IRProgram
        {
            std::string entryPoint;
            std::vector<IRInstruction> instructions;
        };

        IRProgram lower_to_ir(const Program& program);
    }
}
