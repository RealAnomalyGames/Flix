
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "flix/version.hpp"
#include "flix/lexer/lexer.hpp"
#include "flix/parser/parser.hpp"
#include "flix/interpreter/interpreter.hpp"

static void printHelp()
{
    std::cout
        << "Flix " << flix::VERSION << "\n"
        << "Flix Interpreter\n\n"
        << "Usage:\n"
        << "  flix <source-file>\n\n"
        << "Options:\n"
        << "  --help, -h       Show this help message\n"
        << "  --version, -v    Show Flix version\n";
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

    if (argc != 2)
    {
        printHelp();
        return 1;
    }

    const std::string filename = argv[1];

    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cerr << "Flix: Could not open source file: "
                  << filename << '\n';
        return 1;
    }

    std::ostringstream sourceStream;
    sourceStream << file.rdbuf();

    if (file.bad())
    {
        std::cerr << "Flix: Failed to read source file: "
                  << filename << '\n';
        return 1;
    }

    try
    {
        flix::Lexer lexer(sourceStream.str());
        std::vector<flix::Token> tokens = lexer.scanTokens();

        flix::Parser parser(std::move(tokens));
        flix::Program program = parser.parse();

        flix::Interpreter interpreter(std::cout);
        return interpreter.execute(program);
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
    catch (const flix::RuntimeError& error)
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
