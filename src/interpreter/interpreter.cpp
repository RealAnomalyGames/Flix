
#include "flix/interpreter/interpreter.hpp"

#include <ostream>

namespace flix
{
    RuntimeError::RuntimeError(
        int line,
        const std::string& message
    )
        : std::runtime_error(
            "Runtime error at line " +
            std::to_string(line) + ": " +
            message
        ),
          line_(line)
    {
    }

    int RuntimeError::line() const noexcept
    {
        return line_;
    }

    Interpreter::Interpreter(std::ostream& output)
        : output_(output)
    {
    }

    int Interpreter::execute(const Program& program)
    {
        for (const Instruction& instruction : program.instructions)
        {
            switch (instruction.type)
            {
                case InstructionType::Out:
                case InstructionType::Outln:
                {
                    if (instruction.operandType == OperandType::Identifier)
                    {
                        throw RuntimeError(
                            instruction.line,
                            "Variable output is not implemented yet: '" +
                            instruction.argument + "'"
                        );
                    }

                    if (instruction.operandType != OperandType::String)
                    {
                        throw RuntimeError(
                            instruction.line,
                            "Invalid output argument"
                        );
                    }

                    output_ << instruction.argument;

                    if (instruction.type == InstructionType::Outln)
                    {
                        output_ << '\n';
                    }

                    break;
                }

                case InstructionType::Variable:
                {
                    throw RuntimeError(
                        instruction.line,
                        "Variable execution is not implemented yet: '" +
                        instruction.variableName + "'"
                    );
                }

                case InstructionType::Exit:
                {
                    if (instruction.operandType != OperandType::Integer)
                    {
                        throw RuntimeError(
                            instruction.line,
                            "Invalid exit status"
                        );
                    }

                    if (instruction.argument == "0")
                        return 0;

                    if (instruction.argument == "1")
                        return 1;

                    throw RuntimeError(
                        instruction.line,
                        "Unsupported exit status"
                    );
                }
            }
        }

        throw RuntimeError(
            1,
            "Program ended without an exit instruction"
        );
    }
}
