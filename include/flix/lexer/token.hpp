#pragma once

#include <string>

namespace flix
{
    enum class TokenType
    {
        Label,
        Instruction,
        VariableType,
        Identifier,
        String,
        Integer,
        Float,
        Boolean,
        Nil,
        Comma,
        Comment,
        Newline,
        EndOfFile
    };

    struct Token
    {
        TokenType type;
        std::string lexeme;
        std::string value;
        int line;
        int column;
    };

    const char* tokenTypeName(TokenType type);
}
