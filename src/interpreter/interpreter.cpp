
#include "flix/interpreter/interpreter.hpp"

#include <ostream>
#include <unordered_map>

namespace flix
{
    namespace
    {
        struct RuntimeVariable
        {
            VariableType type;
            OperandType valueType;
            std::string value;
        };

        bool valueMatchesType(
            VariableType type,
            OperandType valueType
        )
        {
            if (valueType == OperandType::Nil)
                return true;

            switch (type)
            {
                case VariableType::Integer:
                    return valueType == OperandType::Integer;

                case VariableType::Float:
                    return valueType == OperandType::Float;

                case VariableType::String:
                    return valueType == OperandType::String;

                case VariableType::Boolean:
                    return valueType == OperandType::Boolean;
            }

            return false;
        }

        RuntimeVariable makeVariable(
            VariableType type,
            OperandType valueType,
            const std::string& value,
            int line
        )
        {
            if (!valueMatchesType(type, valueType))
            {
                throw RuntimeError(
                    line,
                    "Value does not match the declared variable type"
                );
            }

            return {
                type,
                valueType,
                valueType == OperandType::Nil ? "" : value
            };
        }
    }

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
        using VariableMap =
            std::unordered_map<std::string, RuntimeVariable>;

        VariableMap globals;
        VariableMap locals;

        // Initialize global variables before execution begins.
        for (const VariableDeclaration& declaration :
             program.globalVariables)
        {
            if (globals.count(declaration.name))
            {
                throw RuntimeError(
                    declaration.line,
                    "Duplicate global variable '" +
                    declaration.name + "'"
                );
            }

            globals.emplace(
                declaration.name,
                makeVariable(
                    declaration.type,
                    declaration.valueType,
                    declaration.value,
                    declaration.line
                )
            );
        }

        for (const Instruction& instruction : program.instructions)
        {
            switch (instruction.type)
            {
                case InstructionType::Variable:
                {
                    RuntimeVariable value = makeVariable(
                        instruction.variableType,
                        instruction.operandType,
                        instruction.argument,
                        instruction.line
                    );

                    auto local = locals.find(instruction.variableName);
                    auto global = globals.find(instruction.variableName);

                    if (local != locals.end())
                    {
                        if (local->second.type != instruction.variableType)
                        {
                            throw RuntimeError(
                                instruction.line,
                                "Cannot change the type of variable '" +
                                instruction.variableName + "'"
                            );
                        }

                        local->second = value;
                    }
                    else if (global != globals.end())
                    {
                        if (global->second.type != instruction.variableType)
                        {
                            throw RuntimeError(
                                instruction.line,
                                "Cannot change the type of global variable '" +
                                instruction.variableName + "'"
                            );
                        }

                        global->second = value;
                    }
                    else
                    {
                        locals.emplace(
                            instruction.variableName,
                            value
                        );
                    }

                    break;
                }

                case InstructionType::Out:
                case InstructionType::Outln:
                {
                    if (instruction.operandType == OperandType::String)
                    {
                        output_ << instruction.argument;
                    }
                    else if (
                        instruction.operandType == OperandType::Identifier
                    )
                    {
                        auto local = locals.find(instruction.argument);
                        auto global = globals.find(instruction.argument);

                        if (local != locals.end())
                        {
                            output_ << local->second.value;
                        }
                        else if (global != globals.end())
                        {
                            output_ << global->second.value;
                        }
                        else
                        {
                            throw RuntimeError(
                                instruction.line,
                                "Unknown variable '" +
                                instruction.argument + "'"
                            );
                        }
                    }
                    else
                    {
                        throw RuntimeError(
                            instruction.line,
                            "Invalid output argument"
                        );
                    }

                    if (instruction.type == InstructionType::Outln)
                        output_ << '\n';

                    break;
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
