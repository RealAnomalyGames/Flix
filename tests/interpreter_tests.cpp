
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

    // Local integer variable
    {
        Program program = parseSource(
            "_start:\n"
            "int score, 100\n"
            "outln score\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "100\n",
            "Initializes and prints local integer variables"
        );
    }

    // All variable types
    {
        Program program = parseSource(
            "_start:\n"
            "int score, 100\n"
            "float speed, 4.5\n"
            "str player_name, \"Player\"\n"
            "bool is_ready, true\n"
            "outln score\n"
            "outln speed\n"
            "outln player_name\n"
            "outln is_ready\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "100\n4.5\nPlayer\ntrue\n",
            "Supports int, float, str, and bool variables"
        );
    }

    // Variable reassignment
    {
        Program program = parseSource(
            "_start:\n"
            "int score, 100\n"
            "int score, 250\n"
            "outln score\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "250\n",
            "Updates existing variables through reassignment"
        );
    }

    // Global variables
    {
        Program program = parseSource(
            "_data:\n"
            "int global_score, 100\n"
            "str game_name, \"Flix\"\n"
            "_start:\n"
            "outln global_score\n"
            "outln game_name\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "100\nFlix\n",
            "Initializes and accesses global variables"
        );
    }

    // Global reassignment
    {
        Program program = parseSource(
            "_data:\n"
            "int global_score, 100\n"
            "_start:\n"
            "int global_score, 500\n"
            "outln global_score\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "500\n",
            "Supports global variable reassignment"
        );
    }

    // Local and global variables
    {
        Program program = parseSource(
            "_data:\n"
            "int global_score, 100\n"
            "_start:\n"
            "int local_score, 25\n"
            "outln global_score\n"
            "outln local_score\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "100\n25\n",
            "Keeps global and local variables independently"
        );
    }

    // Nil values
    {
        Program program = parseSource(
            "_start:\n"
            "str empty_name, nil\n"
            "outln empty_name\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "\n",
            "Prints nil variables as empty values"
        );
    }

    // Reassign nil
    {
        Program program = parseSource(
            "_start:\n"
            "str player_name, nil\n"
            "str player_name, \"Alex\"\n"
            "outln player_name\n"
            "exit 0\n"
        );

        std::ostringstream output;
        Interpreter interpreter(output);
        interpreter.execute(program);

        check(
            output.str() == "Alex\n",
            "Allows nil variables to receive a value"
        );
    }

    // Reject changing a variable's type
    check(
        rejects(
            "_start:\n"
            "int score, 100\n"
            "str score, \"One hundred\"\n"
            "exit 0\n"
        ),
        "Rejects variable type changes"
    );

    std::cout << "\nAll interpreter tests passed.\n";

    return 0;
}
