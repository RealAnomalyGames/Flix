
#pragma once

#include <string>

#include "flix/parser/ast.hpp"

namespace flix
{
    class CodeGenerator
    {
    public:
        std::string generate(const Program& program) const;

    private:
        static std::string escapeString(const std::string& value);
    };
}
