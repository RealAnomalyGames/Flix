#include "flix/lexer/lexer.hpp"
#include "flix/parser/parser.hpp"

#include <cstdlib>
#include <iostream>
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
        parseSource(source);
        return false;
    }
    catch (const ParserError&)
    {
        return true;
    }
}

int main()
{
    // Basic program
    {
        Program program = parseSource(
            "_start:\n"
            "out \"Hello\"\n"
            "exit 0\n"
        );

        check(program.entryPoint == "_start",
              "Recognizes the entry point");

        check(program.instructions.size() == 2,
              "Parses program instructions");
    }

    // Output instructions
    {
        Program program = parseSource(
            "_start:\n"
            "out \"Hello\"\n"
            "outln \"World\"\n"
            "exit 0\n"
        );

        check(
            program.instructions[0].type == InstructionType::Out,
            "Recognizes out"
        );

        check(
            program.instructions[1].type == InstructionType::Outln,
            "Recognizes outln"
        );
    }

    // Identifier arguments
    {
        Program program = parseSource(
            "_start:\n"
            "out message\n"
            "exit 0\n"
        );

        check(
            program.instructions[0].operandType ==
                OperandType::Identifier,
            "Accepts identifier arguments"
        );
    }

    // Exit status
    {
        Program program = parseSource(
            "_start:\n"
            "exit 1\n"
        );

        check(
            program.instructions[0].argument == "1",
            "Accepts exit status 1"
        );
    }

    // Comments
    {
        Program program = parseSource(
            "; Program comment\n"
            "_start:\n"
            "out \"Hello\" ; Inline comment\n"
            "exit 0\n"
        );

        check(
            program.instructions.size() == 2,
            "Ignores comments during parsing"
        );
    }

    // Blank lines
    {
        Program program = parseSource(
            "\n"
            "_start:\n"
            "\n"
            "out \"Hello\"\n"
            "\n"
            "exit 0\n"
        );

        check(
            program.instructions.size() == 2,
            "Allows blank lines"
        );
    }

    // Missing entry point
    check(
        rejects("out \"Hello\"\nexit 0\n"),
        "Rejects missing entry point"
    );

    // Invalid entry point
    check(
        rejects("_main:\nexit 0\n"),
        "Rejects invalid entry point"
    );

    // Duplicate entry point
    check(
        rejects(
            "_start:\n"
            "out \"Hello\"\n"
            "_start:\n"
            "exit 0\n"
        ),
        "Rejects duplicate entry points"
    );

    // Unknown instruction
    check(
        rejects(
            "_start:\n"
            "print \"Hello\"\n"
            "exit 0\n"
        ),
        "Rejects unknown instructions"
    );

    // Missing argument
    check(
        rejects(
            "_start:\n"
            "out\n"
            "exit 0\n"
        ),
        "Rejects missing arguments"
    );

    // Invalid argument type
    check(
        rejects(
            "_start:\n"
            "out 123\n"
            "exit 0\n"
        ),
        "Rejects invalid output arguments"
    );

    // Extra arguments
    check(
        rejects(
            "_start:\n"
            "out \"Hello\" \"World\"\n"
            "exit 0\n"
        ),
        "Rejects extra arguments"
    );

    // Invalid exit status
    check(
        rejects(
            "_start:\n"
            "exit 5\n"
        ),
        "Rejects invalid exit status"
    );

    // Missing exit
    check(
        rejects(
            "_start:\n"
            "out \"Hello\"\n"
        ),
        "Rejects missing exit instruction"
    );

    // Instructions after exit
    check(
        rejects(
            "_start:\n"
            "exit 0\n"
            "out \"Hello\"\n"
        ),
        "Rejects instructions after exit"
    );

    // Labels other than entry point
    check(
        rejects(
            "_start:\n"
            "other:\n"
            "exit 0\n"
        ),
        "Rejects unsupported labels"
    );

    std::cout << "\nAll parser tests passed.\n";

    return 0;
}
