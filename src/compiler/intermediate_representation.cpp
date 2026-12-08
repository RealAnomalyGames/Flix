
#include "flix/compiler/intermediate_representation.hpp"

#include <stdexcept>
#include <unordered_map>

namespace flix::compiler
{
    namespace
    {
        struct LoweredVariable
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

        LoweredVariable makeVariable(
            VariableType type,
            OperandType valueType,
            const std::string& value,
            int line
        )
        {
            if (!valueMatchesType(type, valueType))
            {
                throw std::runtime_error(
                    "Invalid variable value at line " +
                    std::to_string(line)
                );
            }

            return {
                type,
                valueType,
                valueType == OperandType::Nil ? "" : value
            };
        }
    }

    IRProgram lower_to_ir(const Program& program)
    {
        IRProgram result;
        result.entryPoint = program.entryPoint;

        using VariableMap =
            std::unordered_map<std::string, LoweredVariable>;

        VariableMap globals;
        VariableMap locals;

        // Resolve global initial values.
        for (const VariableDeclaration& declaration :
             program.globalVariables)
        {
            if (globals.count(declaration.name))
            {
                throw std::runtime_error(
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

        // Process executable instructions in their original order.
        for (const Instruction& instruction : program.instructions)
        {
            switch (instruction.type)
            {
                case InstructionType::Variable:
                {
                    LoweredVariable value = makeVariable(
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
                            throw std::runtime_error(
                                "Cannot change variable type at line " +
                                std::to_string(instruction.line)
                            );
                        }

                        local->second = value;
                    }
                    else if (global != globals.end())
                    {
                        if (global->second.type != instruction.variableType)
                        {
                            throw std::runtime_error(
                                "Cannot change global variable type at line " +
                                std::to_string(instruction.line)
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
                    IRInstruction ir{};

                    ir.operation =
                        instruction.type == InstructionType::Out
                        ? IROperation::Print
                        : IROperation::PrintLine;

                    ir.line = instruction.line;

                    if (instruction.operandType == OperandType::String)
                    {
                        ir.operandType = IROperandType::String;
                        ir.argument = instruction.argument;
                    }
                    else if (
                        instruction.operandType == OperandType::Identifier
                    )
                    {
                        auto local = locals.find(instruction.argument);
                        auto global = globals.find(instruction.argument);

                        if (local != locals.end())
                        {
                            ir.argument = local->second.value;
                        }
                        else if (global != globals.end())
                        {
                            ir.argument = global->second.value;
                        }
                        else
                        {
                            throw std::runtime_error(
                                "Unknown variable '" +
                                instruction.argument +
                                "' at line " +
                                std::to_string(instruction.line)
                            );
                        }

                        // Variable output becomes ordinary string output.
                        ir.operandType = IROperandType::String;
                    }
                    else
                    {
                        throw std::runtime_error(
                            "Invalid output operand at line " +
                            std::to_string(instruction.line)
                        );
                    }

                    result.instructions.push_back(std::move(ir));
                    break;
                }

                case InstructionType::Exit:
                {
                    IRInstruction ir{};

                    ir.operation = IROperation::Exit;
                    ir.operandType = IROperandType::Integer;
                    ir.argument = instruction.argument;
                    ir.line = instruction.line;

                    result.instructions.push_back(std::move(ir));
                    break;
                }
            }
        }

        return result;
    }
}
