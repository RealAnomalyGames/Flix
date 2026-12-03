
#include "flix/lexer/lexer.hpp"
#include "flix/parser/parser.hpp"
#include "flix/interpreter/interpreter.hpp"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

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

static Program parseSource(const std::string& source)
{
    Lexer lexer(source);
    Parser parser(lexer.scanTokens());
    return parser.parse();
}

static bool rejects(const std::string& source)
{
    try
    {
        Program program = parseSource(source);
        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);
        return false;
    }
    catch (const ParserError&)
    {
        return true;
    }
    catch (const RuntimeError&)
    {
        return true;
    }
}

int main()
{
    // Basic output
    {
        Program program = parseSource(
            "_start:\n"
            "out \"Hello\"\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        int status = interpreter.execute(program);

        check(output.str() == "Hello",
              "out prints without a newline");

        check(status == 0,
              "exit 0 returns success");
    }

    // Newline output
    {
        Program program = parseSource(
            "_start:\n"
            "outln \"Hello\"\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(output.str() == "Hello\n",
              "outln prints with a newline");
    }

    // Multiple instructions
    {
        Program program = parseSource(
            "_start:\n"
            "out \"Hello \"\n"
            "outln \"World\"\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(output.str() == "Hello World\n",
              "Executes multiple instructions in order");
    }

    // Error exit
    {
        Program program = parseSource(
            "_start:\n"
            "outln \"Starting\"\n"
            "exit 1\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        int status = interpreter.execute(program);

        check(output.str() == "Starting\n",
              "Executes instructions before exit");

        check(status == 1,
              "exit 1 returns error status");
    }

    // Comments and blank lines
    {
        Program program = parseSource(
            "; Program comment\n"
            "_start:\n"
            "\n"
            "outln \"Comments and blank lines work\"\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "Comments and blank lines work\n",
            "Ignores comments and blank lines"
        );
    }

    // Undefined variables
    check(
        rejects(
            "_start:\n"
            "out message\n"
            "exit 0\n"
        ),
        "Rejects unresolved identifiers"
    );

    // Declared variables are not executable yet
    check(
        rejects(
            "_start:\n"
            "int score, 100\n"
            "exit 0\n"
        ),
        "Rejects variable execution before M10"
    );

    // Variable output is not executable yet
    check(
        rejects(
            "_start:\n"
            "str message, \"Hello\"\n"
            "out message\n"
            "exit 0\n"
        ),
        "Rejects variable output before M10"
    );

    std::cout << "\nAll interpreter tests passed.\n";

    return 0;
}
