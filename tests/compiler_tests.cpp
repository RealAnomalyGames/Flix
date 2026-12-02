
#include "flix/lexer/lexer.hpp"
#include "flix/parser/parser.hpp"
#include "flix/compiler/code_generator.hpp"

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
    CodeGenerator generator;

    {
        Program program = parseSource(
            "_start:\n"
            "out \"Hello\"\n"
            "exit 0\n"
        );

        const std::string generated = generator.generate(program);

        check(
            generated.find("std::cout << \"Hello\";") != std::string::npos,
            "Generates native output code"
        );

        check(
            generated.find("return 0;") != std::string::npos,
            "Generates successful exit code"
        );
    }

    {
        Program program = parseSource(
            "_start:\n"
            "outln \"Hello\"\n"
            "exit 1\n"
        );

        const std::string generated = generator.generate(program);

        check(
            generated.find("std::cout << \"Hello\" << '\\n';") !=
                std::string::npos,
            "Generates newline output code"
        );

        check(
            generated.find("return 1;") != std::string::npos,
            "Generates error exit code"
        );
    }

    {
        Program program = parseSource(
            "_start:\n"
            "out \"Quote: \\\"Hello\\\"\"\n"
            "exit 0\n"
        );

        const std::string generated = generator.generate(program);

        check(
            generated.find("Quote: \\\"Hello\\\"") != std::string::npos,
            "Escapes string contents correctly"
        );
    }

    {
        Program program = parseSource(
            "_start:\n"
            "out message\n"
            "exit 0\n"
        );

        bool rejected = false;

        try
        {
            generator.generate(program);
        }
        catch (const std::runtime_error&)
        {
            rejected = true;
        }

        check(rejected, "Rejects unresolved identifiers");
    }

    std::cout << "\nAll compiler tests passed.\n";
    return 0;
}
