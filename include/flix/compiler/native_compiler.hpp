#pragma once

#include "flix/compiler/intermediate_representation.hpp"

#include <filesystem>

namespace flix::compiler
{
    class NativeCompiler
    {
    public:
        void compile(
            const IRProgram& program,
            const std::filesystem::path& output
        ) const;
    };
}
