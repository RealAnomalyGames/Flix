#include "flix/compiler/intermediate_representation.hpp"

#include <cassert>
#include <iostream>

int main()
{
    flix::Program program;

    program.entryPoint = "_start";

    program.instructions.push_back({
        flix::InstructionType::Out,
        flix::OperandType::String,
        "Hello",
        2
    });

    program.instructions.push_back({
        flix::InstructionType::Outln,
        flix::OperandType::String,
        "World",
        3
    });

    program.instructions.push_back({
        flix::InstructionType::Exit,
        flix::OperandType::Integer,
        "0",
        4
    });

    flix::compiler::IRProgram ir =
        flix::compiler::lower_to_ir(program);

    assert(ir.entryPoint == "_start");
    assert(ir.instructions.size() == 3);

    assert(
        ir.instructions[0].operation ==
        flix::compiler::IROperation::Print
    );

    assert(
        ir.instructions[0].operandType ==
        flix::compiler::IROperandType::String
    );

    assert(ir.instructions[0].argument == "Hello");
    assert(ir.instructions[0].line == 2);

    assert(
        ir.instructions[1].operation ==
        flix::compiler::IROperation::PrintLine
    );

    assert(ir.instructions[1].argument == "World");

    assert(
        ir.instructions[2].operation ==
        flix::compiler::IROperation::Exit
    );

    assert(
        ir.instructions[2].operandType ==
        flix::compiler::IROperandType::Integer
    );

    assert(ir.instructions[2].argument == "0");

    std::cout << "All IR tests passed.\n";

    return 0;
}
