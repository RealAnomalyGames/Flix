#include "flix/parser/parser.hpp"

#include <utility>

namespace flix
{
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

        bool foundEntryPoint = false;
        bool foundExit = false;

        while (!isAtEnd())
        {
            consumeNewlines();

            if (isAtEnd())
                break;

            // Collect one logical source line.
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

            // Nothing executable may follow exit.
            if (foundExit)
            {
                error(
                    first,
                    "Unexpected content after exit instruction"
                );
            }

            // Validate the entry point.
            if (!foundEntryPoint)
            {
                if (lineTokens.size() != 1 ||
                    first.type != TokenType::Label)
                {
                    error(
                        first,
                        "Expected entry point '_start:'"
                    );
                }

                if (first.value != "_start")
                {
                    error(
                        first,
                        "Invalid entry point. Expected '_start:'"
                    );
                }

                foundEntryPoint = true;
                continue;
            }

            // Labels are not supported inside the initial version.
            if (first.type == TokenType::Label)
            {
                error(
                    first,
                    "Unexpected label. Only '_start:' is supported"
                );
            }

            // Every instruction must begin with a known instruction.
            if (first.type != TokenType::Instruction)
            {
                error(
                    first,
                    "Unknown instruction '" + first.lexeme + "'"
                );
            }

            // All current instructions require exactly one argument.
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
                error(
                    lineTokens[2],
                    "Unexpected extra argument"
                );
            }

            const Token& argument = lineTokens[1];

            Instruction instruction;
            instruction.line = first.line;
            instruction.argument = argument.value;

            if (first.lexeme == "out" ||
                first.lexeme == "outln")
            {
                if (argument.type != TokenType::String &&
                    argument.type != TokenType::Identifier)
                {
                    error(
                        argument,
                        "Expected a string or identifier"
                    );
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
                    error(
                        argument,
                        "Expected exit status 0 or 1"
                    );
                }

                if (argument.value != "0" &&
                    argument.value != "1")
                {
                    error(
                        argument,
                        "Invalid exit status. Expected 0 or 1"
                    );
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
