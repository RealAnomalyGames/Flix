
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "flix/version.hpp"
#include "flix/lexer/lexer.hpp"
#include "flix/parser/parser.hpp"
#include "flix/compiler/code_generator.hpp"

#ifndef FLIX_HOST_CXX_COMPILER
#define FLIX_HOST_CXX_COMPILER "c++"
#endif

#ifndef FLIX_HOST_COMPILER_MSVC
#define FLIX_HOST_COMPILER_MSVC 0
#endif

namespace
{
    void printHelp()
    {
        std::cout
            << "Flix " << flix::VERSION << "\n"
            << "Flix Compiler\n\n"
            << "Usage:\n"
            << "  flixc <source-file> [-o <output-file>]\n\n"
            << "Options:\n"
            << "  -o <file>        Set executable output path\n"
            << "  --help, -h       Show this help message\n"
            << "  --version, -v    Show Flix version\n";
    }

    std::string quoteArgument(const std::string& argument)
    {
        std::string quoted = "\"";

        for (char c : argument)
        {
            if (c == '"')
                quoted += '\\';

            quoted += c;
        }

        quoted += '"';
        return quoted;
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

    int compileNative(
        const std::filesystem::path& generatedSource,
        const std::filesystem::path& outputFile
    )
    {
        const std::string compiler = FLIX_HOST_CXX_COMPILER;

        std::string command = quoteArgument(compiler);

#if FLIX_HOST_COMPILER_MSVC
        const std::filesystem::path objectFile =
            generatedSource.parent_path() /
            (generatedSource.stem().string() + ".obj");

        command += " /nologo /EHsc /std:c++17 /O2 ";
        command += quoteArgument(generatedSource.string());
        command += " /Fo:" + quoteArgument(objectFile.string());
        command += " /Fe:" + quoteArgument(outputFile.string());
#else
        command += " -std=c++17 -O2 ";
        command += quoteArgument(generatedSource.string());
        command += " -o ";
        command += quoteArgument(outputFile.string());
#endif

        return std::system(command.c_str());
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

    if (argc < 2)
    {
        printHelp();
        return 1;
    }

    const std::filesystem::path sourceFile = argv[1];
    std::filesystem::path outputFile;

    if (argc == 2)
    {
        outputFile = defaultOutputName(sourceFile);
    }
    else if (argc == 4 && std::string(argv[2]) == "-o")
    {
        outputFile = argv[3];
    }
    else
    {
        printHelp();
        return 1;
    }

    std::ifstream file(sourceFile);

    if (!file.is_open())
    {
        std::cerr << "Flix: Could not open source file: "
                  << sourceFile.string() << '\n';
        return 1;
    }

    std::ostringstream sourceStream;
    sourceStream << file.rdbuf();

    if (file.bad())
    {
        std::cerr << "Flix: Failed to read source file: "
                  << sourceFile.string() << '\n';
        return 1;
    }

    const std::filesystem::path generatedSource =
        outputFile.string() + ".flix.cpp";

    try
    {
        flix::Lexer lexer(sourceStream.str());
        std::vector<flix::Token> tokens = lexer.scanTokens();

        flix::Parser parser(std::move(tokens));
        flix::Program program = parser.parse();

        flix::CodeGenerator generator;
        const std::string generatedCode = generator.generate(program);

        {
            std::ofstream generatedFile(generatedSource);

            if (!generatedFile.is_open())
            {
                std::cerr << "Flix: Could not create temporary source file\n";
                return 1;
            }

            generatedFile << generatedCode;

            if (!generatedFile)
            {
                std::cerr << "Flix: Failed to write temporary source file\n";
                return 1;
            }
        }

        const int result = compileNative(generatedSource, outputFile);

        std::error_code cleanupError;
        std::filesystem::remove(generatedSource, cleanupError);

        if (result != 0)
        {
            std::cerr << "Flix: Native compilation failed\n";
            return 1;
        }

        std::cout << "Compiled successfully: "
                  << outputFile.string() << '\n';

        return 0;
    }
    catch (const flix::LexerError& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    catch (const flix::ParserError& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Flix: " << error.what() << '\n';
        return 1;
    }
}
