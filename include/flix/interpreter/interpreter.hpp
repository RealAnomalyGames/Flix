
#pragma once

#include <iosfwd>
#include <stdexcept>
#include <string>

#include "flix/parser/ast.hpp"

namespace flix
{
    class RuntimeError : public std::runtime_error
    {
    public:
        RuntimeError(int line, const std::string& message);

        int line() const noexcept;

    private:
        int line_;
    };

    class Interpreter
    {
    public:
        explicit Interpreter(std::ostream& output);

        int execute(const Program& program);

    private:
        std::ostream& output_;
    };
}
