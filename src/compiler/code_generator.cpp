
#include "flix/compiler/code_generator.hpp"

#include <sstream>
#include <stdexcept>

namespace flix
{
    std::string CodeGenerator::escapeString(const std::string& value)
    {
        std::ostringstream result;

        for (unsigned char c : value)
        {
            switch (c)
            {
                case '\\':
                    result << "\\\\";
                    break;

                case '"':
                    result << "\\\"";
                    break;

                case '\n':
                    result << "\\n";
                    break;

                case '\r':
                    result << "\\r";
                    break;

                case '\t':
                    result << "\\t";
                    break;

                case '\0':
                    result << "\\0";
                    break;

                default:
                    result << static_cast<char>(c);
                    break;
            }
        }

        return result.str();
    }

    std::string CodeGenerator::generate(const Program& program) const
    {
        std::ostringstream output;

        output << "#include <iostream>\n\n";
        output << "int main()\n";
        output << "{\n";

        for (const Instruction& instruction : program.instructions)
        {
            switch (instruction.type)
            {
                case InstructionType::Out:
                case InstructionType::Outln:
                {
                    if (instruction.operandType != OperandType::String)
                    {
                        throw std::runtime_error(
                            "Cannot compile unresolved identifier '" +
                            instruction.argument + "' at line " +
                            std::to_string(instruction.line)
                        );
                    }

                    output << "    std::cout << \""
                           << escapeString(instruction.argument)
                           << "\"";

                    if (instruction.type == InstructionType::Outln)
                    {
                        output << " << '\\n'";
                    }

                    output << ";\n";
                    break;
                }

                case InstructionType::Exit:
                {
                    if (instruction.operandType != OperandType::Integer ||
                        (instruction.argument != "0" &&
                         instruction.argument != "1"))
                    {
                        throw std::runtime_error(
                            "Invalid exit status at line " +
                            std::to_string(instruction.line)
                        );
                    }

                    output << "    return "
                           << instruction.argument
                           << ";\n";
                    break;
                }
            }
        }

        output << "    return 0;\n";
        output << "}\n";

        return output.str();
    }
}
