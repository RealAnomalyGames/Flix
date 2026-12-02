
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

static bool runtimeRejects(const std::string& source)
{
    try
    {
        Program program = parseSource(source);
        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);
        return false;
    }
    catch (const RuntimeError&)
    {
        return true;
    }
}

int main()
{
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

        check(output.str() == "Comments and blank lines work\n",
              "Ignores comments and blank lines");
    }

    check(runtimeRejects(
        "_start:\n"
        "out message\n"
        "exit 0\n"),
        "Rejects unresolved identifiers");

    std::cout << "\nAll interpreter tests passed.\n";
    return 0;
}
