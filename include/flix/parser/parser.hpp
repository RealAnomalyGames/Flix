#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "flix/lexer/token.hpp"
#include "flix/parser/ast.hpp"

namespace flix
{
    class ParserError : public std::runtime_error
    {
    public:
        ParserError(
            int line,
            int column,
            const std::string& message
        );

        int line() const noexcept;
        int column() const noexcept;

    private:
        int line_;
        int column_;
    };

    class Parser
    {
    public:
        explicit Parser(std::vector<Token> tokens);

        Program parse();

    private:
        std::vector<Token> tokens_;
        std::size_t current_ = 0;

        bool isAtEnd() const;
        const Token& peek() const;
        const Token& advance();

        void consumeNewlines();
        [[noreturn]] void error(
            const Token& token,
            const std::string& message
        ) const;
    };
}
