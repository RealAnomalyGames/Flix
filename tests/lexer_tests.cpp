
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
    // Labels
    {
        auto tokens = tokenize("_start: _data:");

        check(tokens[0].type == TokenType::Label,
              "Recognizes entry point labels");

        check(tokens[0].value == "_start",
              "Preserves entry point name");

        check(tokens[1].type == TokenType::Label,
              "Recognizes data section labels");

        check(tokens[1].value == "_data",
              "Preserves data section name");
    }

    // Instructions
    {
        auto tokens = tokenize("out outln exit");

        check(tokens[0].type == TokenType::Instruction,
              "Recognizes out");

        check(tokens[1].type == TokenType::Instruction,
              "Recognizes outln");

        check(tokens[2].type == TokenType::Instruction,
              "Recognizes exit");
    }

    // Variable types
    {
        auto tokens = tokenize("int float str bool");

        check(tokens[0].type == TokenType::VariableType,
              "Recognizes int");

        check(tokens[1].type == TokenType::VariableType,
              "Recognizes float");

        check(tokens[2].type == TokenType::VariableType,
              "Recognizes str");

        check(tokens[3].type == TokenType::VariableType,
              "Recognizes bool");
    }

    // Identifiers
    {
        auto tokens = tokenize("player_name game_score");

        check(tokens[0].type == TokenType::Identifier,
              "Recognizes identifiers");

        check(tokens[0].value == "player_name",
              "Preserves snake_case identifiers");

        check(tokens[1].value == "game_score",
              "Recognizes additional variable names");
    }

    // Strings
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
              "Decodes newline escapes");
    }

    // Integers
    {
        auto tokens = tokenize("123");

        check(tokens[0].type == TokenType::Integer,
              "Recognizes integers");

        check(tokens[0].value == "123",
              "Preserves integer values");
    }

    // Floats
    {
        auto tokens = tokenize("3.14 0.5 100.0");

        check(tokens[0].type == TokenType::Float,
              "Recognizes floating-point values");

        check(tokens[0].value == "3.14",
              "Preserves floating-point values");

        check(tokens[1].type == TokenType::Float,
              "Recognizes decimal values");

        check(tokens[2].type == TokenType::Float,
              "Recognizes whole-number floats");
    }

    // Booleans
    {
        auto tokens = tokenize("true false");

        check(tokens[0].type == TokenType::Boolean,
              "Recognizes true");

        check(tokens[1].type == TokenType::Boolean,
              "Recognizes false");
    }

    // Nil
    {
        auto tokens = tokenize("nil");

        check(tokens[0].type == TokenType::Nil,
              "Recognizes nil");
    }

    // Commas
    {
        auto tokens = tokenize("int score, 100");

        check(tokens[2].type == TokenType::Comma,
              "Recognizes commas");

        check(tokens[2].value == ",",
              "Preserves comma value");
    }

    // Comments
    {
        auto tokens = tokenize("; This is a comment");

        check(tokens[0].type == TokenType::Comment,
              "Recognizes comments");

        check(tokens[0].value == "; This is a comment",
              "Preserves comment contents");
    }

    // Newlines
    {
        auto tokens = tokenize("_start:\nout \"Hello\"");

        check(tokens[1].type == TokenType::Newline,
              "Recognizes newlines");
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
