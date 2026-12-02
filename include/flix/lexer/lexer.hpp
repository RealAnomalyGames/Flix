#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "flix/lexer/token.hpp"

namespace flix
{
    class LexerError : public std::runtime_error
    {
    public:
        LexerError(int line, int column, const std::string& message);

        int line() const noexcept;
        int column() const noexcept;

    private:
        int line_;
        int column_;
    };

    class Lexer
    {
    public:
        explicit Lexer(std::string source);

        std::vector<Token> scanTokens();

    private:
        std::string source_;
        std::vector<Token> tokens_;

        std::size_t start_ = 0;
        std::size_t current_ = 0;

        int line_ = 1;
        int column_ = 1;
        int startLine_ = 1;
        int startColumn_ = 1;

        bool isAtEnd() const;
        char advance();
        char peek() const;
        char peekNext() const;

        void scanToken();

        void scanIdentifier();
        void scanString();
        void scanNumber();
        void scanComment();

        void addToken(TokenType type, const std::string& value = "");

        bool isIdentifierStart(char c) const;
        bool isIdentifierPart(char c) const;
        bool isDigit(char c) const;
    };
}
