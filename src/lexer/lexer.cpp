#include "flix/lexer/lexer.hpp"

#include <utility>

namespace flix
{
    const char* tokenTypeName(TokenType type)
    {
        switch (type)
        {
            case TokenType::Label:       return "LABEL";
            case TokenType::Instruction: return "INSTRUCTION";
            case TokenType::VariableType:return "VARIABLE_TYPE";
            case TokenType::Identifier:  return "IDENTIFIER";
            case TokenType::String:      return "STRING";
            case TokenType::Integer:     return "INTEGER";
            case TokenType::Float:       return "FLOAT";
            case TokenType::Boolean:     return "BOOLEAN";
            case TokenType::Nil:         return "NIL";
            case TokenType::Comma:       return "COMMA";
            case TokenType::Comment:     return "COMMENT";
            case TokenType::Newline:     return "NEWLINE";
            case TokenType::EndOfFile:   return "EOF";
        }

        return "UNKNOWN";
    }

    LexerError::LexerError(
        int line,
        int column,
        const std::string& message
    )
        : std::runtime_error(
            "Lexer error at " + std::to_string(line) +
            ":" + std::to_string(column) + ": " + message
        ),
          line_(line),
          column_(column)
    {
    }

    int LexerError::line() const noexcept
    {
        return line_;
    }

    int LexerError::column() const noexcept
    {
        return column_;
    }

    Lexer::Lexer(std::string source)
        : source_(std::move(source))
    {
    }

    bool Lexer::isAtEnd() const
    {
        return current_ >= source_.size();
    }

    char Lexer::advance()
    {
        char c = source_[current_++];
        column_++;
        return c;
    }

    char Lexer::peek() const
    {
        if (isAtEnd())
            return '\0';

        return source_[current_];
    }

    char Lexer::peekNext() const
    {
        if (current_ + 1 >= source_.size())
            return '\0';

        return source_[current_ + 1];
    }

    bool Lexer::isDigit(char c) const
    {
        return c >= '0' && c <= '9';
    }

    bool Lexer::isIdentifierStart(char c) const
    {
        return (c >= 'a' && c <= 'z') ||
               (c >= 'A' && c <= 'Z') ||
               c == '_';
    }

    bool Lexer::isIdentifierPart(char c) const
    {
        return isIdentifierStart(c) || isDigit(c);
    }

    void Lexer::addToken(
        TokenType type,
        const std::string& value
    )
    {
        std::string lexeme = source_.substr(
            start_,
            current_ - start_
        );

        tokens_.push_back({
            type,
            std::move(lexeme),
            value,
            startLine_,
            startColumn_
        });
    }

    void Lexer::scanIdentifier()
    {
        while (isIdentifierPart(peek()))
            advance();

        std::string name = source_.substr(
            start_,
            current_ - start_
        );

        if (peek() == ':')
        {
            advance();
            addToken(TokenType::Label, name);
            return;
        }

        if (name == "out" ||
            name == "outln" ||
            name == "exit")
        {
            addToken(TokenType::Instruction, name);
            return;
        }

        if (name == "int" ||
            name == "float" ||
            name == "str" ||
            name == "bool")
        {
            addToken(TokenType::VariableType, name);
            return;
        }

        if (name == "true" || name == "false")
        {
            addToken(TokenType::Boolean, name);
            return;
        }

        if (name == "nil")
        {
            addToken(TokenType::Nil, name);
            return;
        }

        addToken(TokenType::Identifier, name);
    }

    void Lexer::scanNumber()
    {
        while (isDigit(peek()))
            advance();

        bool isFloat = false;

        if (peek() == '.' && isDigit(peekNext()))
        {
            isFloat = true;
            advance();

            while (isDigit(peek()))
                advance();
        }

        std::string value = source_.substr(
            start_,
            current_ - start_
        );

        addToken(
            isFloat ? TokenType::Float : TokenType::Integer,
            value
        );
    }

    void Lexer::scanString()
    {
        std::string value;

        while (!isAtEnd() && peek() != '"')
        {
            char c = advance();

            if (c == '\n' || c == '\r')
            {
                throw LexerError(
                    startLine_,
                    startColumn_,
                    "Unterminated string"
                );
            }

            if (c == '\\')
            {
                if (isAtEnd())
                {
                    throw LexerError(
                        startLine_,
                        startColumn_,
                        "Unterminated escape sequence"
                    );
                }

                char escaped = advance();

                switch (escaped)
                {
                    case 'n':  value += '\n'; break;
                    case 't':  value += '\t'; break;
                    case 'r':  value += '\r'; break;
                    case '"':  value += '"';  break;
                    case '\\': value += '\\'; break;

                    default:
                        throw LexerError(
                            line_,
                            column_ - 1,
                            "Invalid escape sequence"
                        );
                }
            }
            else
            {
                value += c;
            }
        }

        if (isAtEnd())
        {
            throw LexerError(
                startLine_,
                startColumn_,
                "Unterminated string"
            );
        }

        advance();
        addToken(TokenType::String, value);
    }

    void Lexer::scanComment()
    {
        while (!isAtEnd() &&
               peek() != '\n' &&
               peek() != '\r')
        {
            advance();
        }

        std::string value = source_.substr(
            start_,
            current_ - start_
        );

        addToken(TokenType::Comment, value);
    }

    void Lexer::scanToken()
    {
        char c = advance();

        switch (c)
        {
            case ' ':
            case '\t':
            case '\f':
                return;

            case '\r':
            {
                if (peek() == '\n')
                    advance();

                addToken(TokenType::Newline, "\n");
                line_++;
                column_ = 1;
                return;
            }

            case '\n':
                addToken(TokenType::Newline, "\n");
                line_++;
                column_ = 1;
                return;

            case ';':
                scanComment();
                return;

            case '"':
                scanString();
                return;

            case ',':
                addToken(TokenType::Comma, ",");
                return;

            default:
                if (isIdentifierStart(c))
                {
                    scanIdentifier();
                    return;
                }

                if (isDigit(c))
                {
                    scanNumber();
                    return;
                }

                throw LexerError(
                    startLine_,
                    startColumn_,
                    std::string("Unexpected character '") + c + "'"
                );
        }
    }

    std::vector<Token> Lexer::scanTokens()
    {
        tokens_.clear();

        current_ = 0;
        start_ = 0;
        line_ = 1;
        column_ = 1;

        while (!isAtEnd())
        {
            start_ = current_;
            startLine_ = line_;
            startColumn_ = column_;

            scanToken();

            // advance() already updates column_. Do not add the
            // consumed character count a second time.
        }

        tokens_.push_back({
            TokenType::EndOfFile,
            "",
            "",
            line_,
            column_
        });

        return tokens_;
    }
}
