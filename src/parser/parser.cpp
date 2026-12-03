#include "flix/parser/parser.hpp"

#include <unordered_map>
#include <utility>

namespace flix
{
    namespace
    {
        bool isValidVariableName(const std::string& name)
        {
            if (name.empty() || name[0] < 'a' || name[0] > 'z')
                return false;

            bool previousUnderscore = false;

            for (std::size_t i = 0; i < name.size(); ++i)
            {
                char c = name[i];

                if (c == '_')
                {
                    if (previousUnderscore || i == name.size() - 1)
                        return false;

                    previousUnderscore = true;
                    continue;
                }

                if (!((c >= 'a' && c <= 'z') ||
                      (c >= '0' && c <= '9')))
                {
                    return false;
                }

                previousUnderscore = false;
            }

            return true;
        }

        VariableType parseVariableType(const Token& token)
        {
            if (token.value == "int")
                return VariableType::Integer;

            if (token.value == "float")
                return VariableType::Float;

            if (token.value == "str")
                return VariableType::String;

            return VariableType::Boolean;
        }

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

        const char* variableTypeName(VariableType type)
        {
            switch (type)
            {
                case VariableType::Integer: return "int";
                case VariableType::Float:   return "float";
                case VariableType::String:  return "str";
                case VariableType::Boolean: return "bool";
            }

            return "unknown";
        }
    }

    ParserError::ParserError(
        int line,
        int column,
        const std::string& message
    )
        : std::runtime_error(
            "Parser error at " +
            std::to_string(line) + ":" +
            std::to_string(column) + ": " +
            message
        ),
          line_(line),
          column_(column)
    {
    }

    int ParserError::line() const noexcept
    {
        return line_;
    }

    int ParserError::column() const noexcept
    {
        return column_;
    }

    Parser::Parser(std::vector<Token> tokens)
        : tokens_(std::move(tokens))
    {
    }

    bool Parser::isAtEnd() const
    {
        return current_ >= tokens_.size() ||
               tokens_[current_].type == TokenType::EndOfFile;
    }

    const Token& Parser::peek() const
    {
        static const Token eofToken{
            TokenType::EndOfFile,
            "",
            "",
            1,
            1
        };

        if (current_ >= tokens_.size())
            return eofToken;

        return tokens_[current_];
    }

    const Token& Parser::advance()
    {
        if (!isAtEnd())
            current_++;

        return tokens_[current_ - 1];
    }

    void Parser::consumeNewlines()
    {
        while (!isAtEnd() &&
               (peek().type == TokenType::Newline ||
                peek().type == TokenType::Comment))
        {
            advance();
        }
    }

    [[noreturn]] void Parser::error(
        const Token& token,
        const std::string& message
    ) const
    {
        throw ParserError(
            token.line,
            token.column,
            message
        );
    }

    Program Parser::parse()
    {
        current_ = 0;

        Program program;
        program.entryPoint = "_start";

        bool foundDataSection = false;
        bool foundEntryPoint = false;
        bool foundExit = false;
        bool inDataSection = false;

        std::unordered_map<std::string, VariableType> globalVariables;
        std::unordered_map<std::string, VariableType> localVariables;

        while (!isAtEnd())
        {
            consumeNewlines();

            if (isAtEnd())
                break;

            std::vector<Token> lineTokens;

            while (!isAtEnd() &&
                   peek().type != TokenType::Newline)
            {
                if (peek().type == TokenType::Comment)
                {
                    advance();
                    break;
                }

                lineTokens.push_back(advance());
            }

            if (!isAtEnd() &&
                peek().type == TokenType::Newline)
            {
                advance();
            }

            if (lineTokens.empty())
                continue;

            const Token& first = lineTokens.front();

            if (foundExit)
            {
                error(first, "Unexpected content after exit instruction");
            }

            // Section labels.
            if (first.type == TokenType::Label)
            {
                if (lineTokens.size() != 1)
                    error(first, "Unexpected content after section label");

                if (first.value == "_data")
                {
                    if (foundDataSection)
                        error(first, "Duplicate '_data:' section");

                    if (foundEntryPoint)
                        error(first, "'_data:' must appear before '_start:'");

                    foundDataSection = true;
                    inDataSection = true;
                    continue;
                }

                if (first.value == "_start")
                {
                    if (foundEntryPoint)
                        error(first, "Duplicate '_start:' section");

                    foundEntryPoint = true;
                    inDataSection = false;
                    continue;
                }

                error(first, "Unknown section label '" + first.value + "'");
            }

            if (!foundEntryPoint && !inDataSection)
            {
                error(first, "Expected entry point '_start:'");
            }

            // Variable declarations and assignments.
            if (first.type == TokenType::VariableType)
            {
                if (lineTokens.size() != 4)
                {
                    error(
                        first,
                        "Expected syntax: vartype variable_name, value"
                    );
                }

                const Token& nameToken = lineTokens[1];
                const Token& commaToken = lineTokens[2];
                const Token& valueToken = lineTokens[3];

                if (nameToken.type != TokenType::Identifier)
                    error(nameToken, "Expected a variable name");

                if (!isValidVariableName(nameToken.value))
                {
                    error(
                        nameToken,
                        "Invalid variable name. Use strict snake_case"
                    );
                }

                if (commaToken.type != TokenType::Comma)
                    error(commaToken, "Expected ',' after variable name");

                VariableType declaredType = parseVariableType(first);

                OperandType valueType;

                switch (valueToken.type)
                {
                    case TokenType::String:
                        valueType = OperandType::String;
                        break;

                    case TokenType::Integer:
                        valueType = OperandType::Integer;
                        break;

                    case TokenType::Float:
                        valueType = OperandType::Float;
                        break;

                    case TokenType::Boolean:
                        valueType = OperandType::Boolean;
                        break;

                    case TokenType::Nil:
                        valueType = OperandType::Nil;
                        break;

                    default:
                        error(
                            valueToken,
                            "Expected a literal value or nil"
                        );
                }

                if (!valueMatchesType(declaredType, valueType))
                {
                    error(
                        valueToken,
                        "Value does not match variable type '" +
                        std::string(variableTypeName(declaredType)) + "'"
                    );
                }

                if (inDataSection)
                {
                    if (globalVariables.count(nameToken.value))
                    {
                        if (globalVariables[nameToken.value] != declaredType)
                        {
                            error(
                                nameToken,
                                "Cannot change the type of global variable '" +
                                nameToken.value + "'"
                            );
                        }

                        error(
                            nameToken,
                            "Duplicate global variable declaration '" +
                            nameToken.value + "'"
                        );
                    }

                    globalVariables[nameToken.value] = declaredType;

                    program.globalVariables.push_back({
                        declaredType,
                        nameToken.value,
                        valueType,
                        valueToken.value,
                        first.line
                    });
                }
                else
                {
                    auto local = localVariables.find(nameToken.value);
                    auto global = globalVariables.find(nameToken.value);

                    VariableType existingType;

                    if (local != localVariables.end())
                    {
                        existingType = local->second;
                    }
                    else if (global != globalVariables.end())
                    {
                        existingType = global->second;
                    }
                    else
                    {
                        localVariables[nameToken.value] = declaredType;
                        existingType = declaredType;
                    }

                    if (existingType != declaredType)
                    {
                        error(
                            nameToken,
                            "Cannot change the type of variable '" +
                            nameToken.value + "'"
                        );
                    }

                    Instruction instruction{};
                    instruction.type = InstructionType::Variable;
                    instruction.operandType = valueType;
                    instruction.argument = valueToken.value;
                    instruction.line = first.line;
                    instruction.variableType = declaredType;
                    instruction.variableName = nameToken.value;

                    program.instructions.push_back(
                        std::move(instruction)
                    );
                }

                continue;
            }

            if (inDataSection)
            {
                error(
                    first,
                    "Only variable declarations are allowed inside '_data:'"
                );
            }

            if (first.type != TokenType::Instruction)
            {
                error(
                    first,
                    "Unknown instruction '" + first.lexeme + "'"
                );
            }

            if (lineTokens.size() < 2)
            {
                error(
                    first,
                    "Missing argument for instruction '" +
                    first.lexeme + "'"
                );
            }

            if (lineTokens.size() > 2)
            {
                error(lineTokens[2], "Unexpected extra argument");
            }

            const Token& argument = lineTokens[1];

            Instruction instruction{};
            instruction.line = first.line;
            instruction.argument = argument.value;

            if (first.lexeme == "out" ||
                first.lexeme == "outln")
            {
                if (argument.type != TokenType::String &&
                    argument.type != TokenType::Identifier)
                {
                    error(argument, "Expected a string or variable name");
                }

                if (argument.type == TokenType::Identifier)
                {
                    bool exists =
                        localVariables.count(argument.value) ||
                        globalVariables.count(argument.value);

                    if (!exists)
                    {
                        error(
                            argument,
                            "Unknown variable '" + argument.value + "'"
                        );
                    }
                }

                instruction.type =
                    first.lexeme == "out"
                    ? InstructionType::Out
                    : InstructionType::Outln;

                instruction.operandType =
                    argument.type == TokenType::String
                    ? OperandType::String
                    : OperandType::Identifier;
            }
            else if (first.lexeme == "exit")
            {
                if (argument.type != TokenType::Integer)
                {
                    error(argument, "Expected exit status 0 or 1");
                }

                if (argument.value != "0" &&
                    argument.value != "1")
                {
                    error(argument, "Invalid exit status. Expected 0 or 1");
                }

                instruction.type = InstructionType::Exit;
                instruction.operandType = OperandType::Integer;

                foundExit = true;
            }
            else
            {
                error(
                    first,
                    "Unknown instruction '" + first.lexeme + "'"
                );
            }

            program.instructions.push_back(
                std::move(instruction)
            );
        }

        if (!foundEntryPoint)
        {
            throw ParserError(
                1,
                1,
                "Missing required entry point '_start:'"
            );
        }

        if (!foundExit)
        {
            throw ParserError(
                1,
                1,
                "Missing required exit instruction"
            );
        }

        return program;
    }
}
