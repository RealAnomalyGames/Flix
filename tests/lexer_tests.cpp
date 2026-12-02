#include "flix/lexer/lexer.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using namespace flix;

static void check(bool condition, const std::string& message)
{
    if (!condition)
    {
        std::cerr << "[FAIL] " << message << '\n';
        std::exit(1);
    }

    std::cout << "[PASS] " << message << '\n';
}

static std::vector<Token> tokenize(const std::string& source)
{
    Lexer lexer(source);
    return lexer.scanTokens();
}

int main()
{
    // Label recognition
    {
        auto tokens = tokenize("_start:");

        check(tokens[0].type == TokenType::Label,
              "Recognizes entry point labels");

        check(tokens[0].value == "_start",
              "Preserves label name");
    }

    // Instruction recognition
    {
        auto tokens = tokenize("out outln exit");

        check(tokens[0].type == TokenType::Instruction,
              "Recognizes out");

        check(tokens[1].type == TokenType::Instruction,
              "Recognizes outln");

        check(tokens[2].type == TokenType::Instruction,
              "Recognizes exit");
    }

    // String recognition
    {
        auto tokens = tokenize("\"Hello, World!\"");

        check(tokens[0].type == TokenType::String,
              "Recognizes strings");

        check(tokens[0].value == "Hello, World!",
              "Preserves string contents");
    }

    // Escape sequences
    {
        auto tokens = tokenize("\"Hello\\nWorld\"");

        check(tokens[0].value == "Hello\nWorld",
              "Decodes newline escape sequences");
    }

    // Integer recognition
    {
        auto tokens = tokenize("exit 0");

        check(tokens[1].type == TokenType::Integer,
              "Recognizes integers");

        check(tokens[1].value == "0",
              "Preserves integer values");
    }

    // Comment recognition
    {
        auto tokens = tokenize("; This is a comment");

        check(tokens[0].type == TokenType::Comment,
              "Recognizes comments");

        check(tokens[0].value == "; This is a comment",
              "Preserves comment contents");
    }

    // Newline recognition
    {
        auto tokens = tokenize("_start:\nout \"Hello\"");

        check(tokens[1].type == TokenType::Newline,
              "Recognizes newlines");
    }

    // Identifier recognition
    {
        auto tokens = tokenize("message");

        check(tokens[0].type == TokenType::Identifier,
              "Recognizes identifiers");
    }

    // End of file
    {
        auto tokens = tokenize("_start:");

        check(tokens.back().type == TokenType::EndOfFile,
              "Recognizes end of file");
    }

    // Invalid characters
    {
        bool failed = false;

        try
        {
            tokenize("@");
        }
        catch (const LexerError&)
        {
            failed = true;
        }

        check(failed, "Rejects unexpected characters");
    }

    // Unterminated strings
    {
        bool failed = false;

        try
        {
            tokenize("\"Hello World");
        }
        catch (const LexerError&)
        {
            failed = true;
        }

        check(failed, "Rejects unterminated strings");
    }

    std::cout << "\nAll lexer tests passed.\n";

    return 0;
}
