#include "flix/compiler/intermediate_representation.hpp"

#include <stdexcept>

namespace flix::compiler
{
    IRProgram lower_to_ir(const Program& program)
    {
        IRProgram result;
        result.entryPoint = program.entryPoint;

        for (const auto& instruction : program.instructions)
        {
            IRInstruction ir{};

            switch (instruction.type)
            {
                case InstructionType::Out:
                    ir.operation = IROperation::Print;
                    break;

                case InstructionType::Outln:
                    ir.operation = IROperation::PrintLine;
                    break;

                case InstructionType::Exit:
                    ir.operation = IROperation::Exit;
                    break;

                default:
                    throw std::runtime_error("Unknown instruction.");
            }

            switch (instruction.operandType)
            {
                case OperandType::String:
                    ir.operandType = IROperandType::String;
                    break;

                case OperandType::Identifier:
                    ir.operandType = IROperandType::Identifier;
                    break;

                case OperandType::Integer:
                    ir.operandType = IROperandType::Integer;
                    break;

                default:
                    throw std::runtime_error("Unknown operand.");
            }

            ir.argument = instruction.argument;
            ir.line = instruction.line;

            result.instructions.push_back(std::move(ir));
        }

        return result;
    }
}
