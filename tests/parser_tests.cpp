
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
    catch (const std::exception&)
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
              "Recognizes entry point");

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

        check(program.instructions[0].type == InstructionType::Out,
              "Recognizes out");

        check(program.instructions[1].type == InstructionType::Outln,
              "Recognizes outln");
    }

    // Output identifiers
    {
        Program program = parseSource(
            "_start:\n"
            "str message, \"Hello\"\n"
            "out message\n"
            "exit 0\n"
        );

        check(
            program.instructions[1].operandType == OperandType::Identifier,
            "Accepts declared variable arguments"
        );
    }

    // Exit status
    {
        Program program = parseSource(
            "_start:\n"
            "exit 1\n"
        );

        check(program.instructions[0].argument == "1",
              "Accepts exit status 1");
    }

    // Comments
    {
        Program program = parseSource(
            "; Program comment\n"
            "_start:\n"
            "out \"Hello\" ; Inline comment\n"
            "exit 0\n"
        );

        check(program.instructions.size() == 2,
              "Ignores comments");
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

        check(program.instructions.size() == 2,
              "Allows blank lines");
    }

    // Global variables
    {
        Program program = parseSource(
            "_data:\n"
            "int global_score, 100\n"
            "str game_name, \"Flix\"\n"
            "_start:\n"
            "outln global_score\n"
            "exit 0\n"
        );

        check(program.globalVariables.size() == 2,
              "Parses global variable declarations");

        check(
            program.globalVariables[0].name == "global_score",
            "Preserves global variable names"
        );

        check(
            program.globalVariables[0].type == VariableType::Integer,
            "Preserves global variable types"
        );

        check(
            program.globalVariables[0].value == "100",
            "Preserves global variable values"
        );

        check(
            program.globalVariables[1].type == VariableType::String,
            "Parses global string variables"
        );
    }

    // Local variables
    {
        Program program = parseSource(
            "_start:\n"
            "int local_score, 25\n"
            "str player_name, \"Alex\"\n"
            "exit 0\n"
        );

        check(program.instructions.size() == 3,
              "Parses local variables as instructions");

        check(
            program.instructions[0].type == InstructionType::Variable,
            "Recognizes local variable declarations"
        );

        check(
            program.instructions[0].variableName == "local_score",
            "Preserves local variable names"
        );

        check(
            program.instructions[0].variableType == VariableType::Integer,
            "Preserves local variable types"
        );
    }

    // All variable types
    {
        Program program = parseSource(
            "_start:\n"
            "int score, 10\n"
            "float speed, 2.5\n"
            "str player_name, \"Alex\"\n"
            "bool is_running, true\n"
            "exit 0\n"
        );

        check(program.instructions.size() == 5,
              "Parses all four variable types");

        check(
            program.instructions[0].variableType == VariableType::Integer,
            "Parses integer declarations"
        );

        check(
            program.instructions[1].variableType == VariableType::Float,
            "Parses float declarations"
        );

        check(
            program.instructions[2].variableType == VariableType::String,
            "Parses string declarations"
        );

        check(
            program.instructions[3].variableType == VariableType::Boolean,
            "Parses Boolean declarations"
        );
    }

    // Nil values
    {
        Program program = parseSource(
            "_start:\n"
            "int score, nil\n"
            "float speed, nil\n"
            "str player_name, nil\n"
            "bool is_running, nil\n"
            "exit 0\n"
        );

        check(
            program.instructions[0].operandType == OperandType::Nil,
            "Accepts nil for integer variables"
        );

        check(
            program.instructions[1].operandType == OperandType::Nil,
            "Accepts nil for float variables"
        );

        check(
            program.instructions[2].operandType == OperandType::Nil,
            "Accepts nil for string variables"
        );

        check(
            program.instructions[3].operandType == OperandType::Nil,
            "Accepts nil for Boolean variables"
        );
    }

    // Reassignment
    {
        Program program = parseSource(
            "_start:\n"
            "int score, 10\n"
            "int score, 20\n"
            "exit 0\n"
        );

        check(program.instructions.size() == 3,
              "Parses variable reassignment");

        check(
            program.instructions[1].argument == "20",
            "Preserves reassigned value"
        );
    }

    // Global reassignment
    {
        Program program = parseSource(
            "_data:\n"
            "int score, 10\n"
            "_start:\n"
            "int score, 20\n"
            "exit 0\n"
        );

        check(program.globalVariables.size() == 1,
              "Preserves global variable declaration");

        check(
            program.instructions[0].type == InstructionType::Variable,
            "Recognizes global variable reassignment"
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

    // Invalid output argument
    check(
        rejects(
            "_start:\n"
            "out 123\n"
            "exit 0\n"
        ),
        "Rejects invalid output arguments"
    );

    // Undefined output variable
    check(
        rejects(
            "_start:\n"
            "out unknown_variable\n"
            "exit 0\n"
        ),
        "Rejects undefined output variables"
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

    // Unsupported labels
    check(
        rejects(
            "_start:\n"
            "other:\n"
            "exit 0\n"
        ),
        "Rejects unsupported labels"
    );

    // Invalid variable names
    check(
        rejects(
            "_start:\n"
            "int PlayerName, 10\n"
            "exit 0\n"
        ),
        "Rejects uppercase variable names"
    );

    check(
        rejects(
            "_start:\n"
            "int player__name, 10\n"
            "exit 0\n"
        ),
        "Rejects consecutive underscores"
    );

    check(
        rejects(
            "_start:\n"
            "int player_name_, 10\n"
            "exit 0\n"
        ),
        "Rejects trailing underscores"
    );

    check(
        rejects(
            "_start:\n"
            "int 1player, 10\n"
            "exit 0\n"
        ),
        "Rejects names beginning with numbers"
    );

    // Type mismatches
    check(
        rejects(
            "_start:\n"
            "int score, 2.5\n"
            "exit 0\n"
        ),
        "Rejects float values assigned to integers"
    );

    check(
        rejects(
            "_start:\n"
            "bool is_running, \"true\"\n"
            "exit 0\n"
        ),
        "Rejects string values assigned to Booleans"
    );

    // Missing initial value
    check(
        rejects(
            "_start:\n"
            "int score,\n"
            "exit 0\n"
        ),
        "Rejects missing variable values"
    );

    // Multiple values
    check(
        rejects(
            "_start:\n"
            "int score, 10, 20\n"
            "exit 0\n"
        ),
        "Rejects multiple values on one line"
    );

    // Duplicate global section
    check(
        rejects(
            "_data:\n"
            "int score, 10\n"
            "_data:\n"
            "int speed, 20\n"
            "_start:\n"
            "exit 0\n"
        ),
        "Rejects duplicate data sections"
    );

    // Data section after entry point
    check(
        rejects(
            "_start:\n"
            "_data:\n"
            "int score, 10\n"
            "exit 0\n"
        ),
        "Rejects data sections after entry point"
    );

    // Invalid content in data section
    check(
        rejects(
            "_data:\n"
            "out \"Hello\"\n"
            "_start:\n"
            "exit 0\n"
        ),
        "Rejects instructions inside data section"
    );

    std::cout << "\nAll parser tests passed.\n";
    return 0;
}
