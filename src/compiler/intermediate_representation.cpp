#include "flix/compiler/intermediate_representation.hpp"

#include <stdexcept>

namespace flix
{
    namespace compiler
    {
        namespace
        {
            IROperation convert_operation(InstructionType type)
            {
                switch (type)
                {
                    case InstructionType::Out:
                        return IROperation::Print;

                    case InstructionType::Outln:
                        return IROperation::PrintLine;

                    case InstructionType::Exit:
                        return IROperation::Exit;
                }

                throw std::invalid_argument(
                    "Unknown Flix instruction type."
                );
            }

            IROperandType convert_operand_type(OperandType type)
            {
                switch (type)
                {
                    case OperandType::String:
                        return IROperandType::String;

                    case OperandType::Identifier:
                        return IROperandType::Identifier;

                    case OperandType::Integer:
                        return IROperandType::Integer;
                }

                throw std::invalid_argument(
                    "Unknown Flix operand type."
                );
            }
        }

        IRProgram lower_to_ir(const Program& program)
        {
            IRProgram result;

            result.entryPoint = program.entryPoint;
            result.instructions.reserve(
                program.instructions.size()
            );

            for (const Instruction& instruction : program.instructions)
            {
                IRInstruction irInstruction;

                irInstruction.operation =
                    convert_operation(instruction.type);

                irInstruction.operandType =
                    convert_operand_type(instruction.operandType);

                irInstruction.argument = instruction.argument;
                irInstruction.line = instruction.line;

                result.instructions.push_back(
                    std::move(irInstruction)
                );
            }

            return result;
        }
    }
}
