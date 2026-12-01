#include <iostream>
#include <string>

#include "flix/version.hpp"

int main(int argc, char* argv[])
{
    if (argc > 1)
    {
        const std::string argument = argv[1];

        if (argument == "--version" || argument == "-v")
        {
            std::cout << flix::NAME << " Interpreter "
                      << flix::VERSION << '\n';
            return 0;
        }

        if (argument == "--help" || argument == "-h")
        {
            std::cout << "Flix Interpreter " << flix::VERSION << "\n\n";
            std::cout << "Usage: flix <source-file>\n\n";
            std::cout << "Options:\n";
            std::cout << "  -h, --help       Display this help message\n";
            std::cout << "  -v, --version    Display version information\n";

            return 0;
        }
    }

    std::cout << "Flix Interpreter " << flix::VERSION << '\n';
    std::cout << "Language runtime is not yet implemented.\n";

    return 0;
}
