#pragma once

#include <string>
#include <vector>

namespace flix
{
    enum class InstructionType
    {
        Out,
        Outln,
        Exit,
        Variable
    };

    enum class OperandType
    {
        String,
        Identifier,
        Integer,
        Float,
        Boolean,
        Nil
    };

    enum class VariableType
    {
        Integer,
        Float,
        String,
        Boolean
    };

    struct VariableDeclaration
    {
        VariableType type;
        std::string name;
        OperandType valueType;
        std::string value;
        int line;
    };

    struct Instruction
    {
        InstructionType type;
        OperandType operandType;
        std::string argument;
        int line;

        // Used by variable declarations and assignments.
        VariableType variableType = VariableType::Integer;
        std::string variableName;
    };

    struct Program
    {
        std::string entryPoint;

        // Variables declared under _data:.
        std::vector<VariableDeclaration> globalVariables;

        // Executable instructions, including local variable declarations.
        std::vector<Instruction> instructions;
    };
}
