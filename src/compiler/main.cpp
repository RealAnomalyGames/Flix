#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "flix/version.hpp"
#include "flix/lexer/lexer.hpp"
#include "flix/parser/parser.hpp"
#include "flix/compiler/intermediate_representation.hpp"
#include "flix/compiler/native_compiler.hpp"

namespace
{
    void printHelp()
    {
        std::cout
            << "Flix " << flix::VERSION << "\n"
            << "Flix Native Compiler\n\n"
            << "Usage:\n"
            << "  flixc <source-file> [-o <output-file>]\n\n"
            << "Options:\n"
            << "  -o <file>        Set executable output path\n"
            << "  --help, -h       Show this help message\n"
            << "  --version, -v    Show Flix version\n";
    }

    std::string defaultOutputName(
        const std::filesystem::path& source
    )
    {
        std::string name = source.stem().string();

#ifdef _WIN32
        name += ".exe";
#endif

        return name;
    }
}

int main(int argc, char* argv[])
{
    if (argc == 2)
    {
        const std::string argument = argv[1];

        if (argument == "--version" || argument == "-v")
        {
            std::cout << "Flix " << flix::VERSION << '\n';
            return 0;
        }

        if (argument == "--help" || argument == "-h")
        {
            printHelp();
            return 0;
        }
    }

    if (argc != 2 && argc != 4)
    {
        printHelp();
        return 1;
    }

    const std::filesystem::path sourceFile = argv[1];
    const std::filesystem::path outputFile =
        argc == 4 && std::string(argv[2]) == "-o"
        ? std::filesystem::path(argv[3])
        : std::filesystem::path(defaultOutputName(sourceFile));

    if (argc == 4 && std::string(argv[2]) != "-o")
    {
        printHelp();
        return 1;
    }

    std::ifstream file(sourceFile);

    if (!file)
    {
        std::cerr << "Flix: Could not open source file: "
                  << sourceFile.string() << '\n';
        return 1;
    }

    std::ostringstream sourceStream;
    sourceStream << file.rdbuf();

    if (file.bad())
    {
        std::cerr << "Flix: Failed to read source file.\n";
        return 1;
    }

    try
    {
        flix::Lexer lexer(sourceStream.str());
        flix::Parser parser(lexer.scanTokens());

        const flix::Program program = parser.parse();

        const flix::compiler::IRProgram ir =
            flix::compiler::lower_to_ir(program);

        flix::compiler::NativeCompiler compiler;
        compiler.compile(ir, outputFile);

        std::cout << "Compiled successfully: "
                  << outputFile.string() << '\n';

        return 0;
    }
    catch (const flix::LexerError& error)
    {
        std::cerr << error.what() << '\n';
    }
    catch (const flix::ParserError& error)
    {
        std::cerr << error.what() << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << "Flix: " << error.what() << '\n';
    }

    return 1;
}
