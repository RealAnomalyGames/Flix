#include "flix/lexer/lexer.hpp"
#include "flix/parser/parser.hpp"
#include "flix/compiler/intermediate_representation.hpp"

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

int main()
{
    {
        const Program program = parseSource(
            "_start:\n"
            "out \"Hello\"\n"
            "outln \"World\"\n"
            "exit 0\n"
        );

        const auto ir = compiler::lower_to_ir(program);

        check(ir.entryPoint == "_start", "Preserves program entry point");
        check(ir.instructions.size() == 3, "Lowers all instructions");

        check(
            ir.instructions[0].operation ==
                compiler::IROperation::Print,
            "Lowers out instruction"
        );

        check(
            ir.instructions[1].operation ==
                compiler::IROperation::PrintLine,
            "Lowers outln instruction"
        );

        check(
            ir.instructions[2].operation ==
                compiler::IROperation::Exit,
            "Lowers exit instruction"
        );

        check(
            ir.instructions[0].argument == "Hello",
            "Preserves string arguments"
        );

        check(
            ir.instructions[2].argument == "0",
            "Preserves exit status"
        );
    }

    std::cout << "\nAll compiler IR tests passed.\n";
    return 0;
}
