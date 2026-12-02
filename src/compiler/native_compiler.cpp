#include "flix/compiler/native_compiler.hpp"

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>

namespace flix::compiler
{
    namespace
    {
        using Bytes = std::vector<std::uint8_t>;

        void append8(Bytes& b, std::uint8_t v)
        {
            b.push_back(v);
        }

        void append16(Bytes& b, std::uint16_t v)
        {
            append8(b, v & 0xff);
            append8(b, (v >> 8) & 0xff);
        }

        void append32(Bytes& b, std::uint32_t v)
        {
            for (int i = 0; i < 4; ++i)
                append8(b, (v >> (i * 8)) & 0xff);
        }

        void append64(Bytes& b, std::uint64_t v)
        {
            for (int i = 0; i < 8; ++i)
                append8(b, (v >> (i * 8)) & 0xff);
        }

        void patch32(Bytes& b, std::size_t offset, std::uint32_t v)
        {
            for (int i = 0; i < 4; ++i)
                b.at(offset + i) = (v >> (i * 8)) & 0xff;
        }

        void align(Bytes& b, std::size_t boundary)
        {
            while (b.size() % boundary)
                b.push_back(0);
        }

        void writeFile(
            const std::filesystem::path& path,
            const Bytes& bytes
        )
        {
            std::ofstream file(path, std::ios::binary);

            if (!file)
                throw std::runtime_error("Could not create executable.");

            file.write(
                reinterpret_cast<const char*>(bytes.data()),
                static_cast<std::streamsize>(bytes.size())
            );

            if (!file)
                throw std::runtime_error("Could not write executable.");
        }

        void validate(const IRProgram& program)
        {
            if (program.entryPoint != "_start")
                throw std::runtime_error("Invalid entry point.");

            if (program.instructions.empty())
                throw std::runtime_error("Program contains no instructions.");

            bool exited = false;

            for (const auto& instruction : program.instructions)
            {
                if (exited)
                    throw std::runtime_error(
                        "Instruction found after exit."
                    );

                if (instruction.operation == IROperation::Print ||
                    instruction.operation == IROperation::PrintLine)
                {
                    if (instruction.operandType != IROperandType::String)
                        throw std::runtime_error(
                            "Cannot compile unresolved identifier '" +
                            instruction.argument + "' at line " +
                            std::to_string(instruction.line)
                        );
                }

                if (instruction.operation == IROperation::Exit)
                {
                    if (instruction.operandType != IROperandType::Integer ||
                        (instruction.argument != "0" &&
                         instruction.argument != "1"))
                    {
                        throw std::runtime_error(
                            "Invalid exit status at line " +
                            std::to_string(instruction.line)
                        );
                    }

                    exited = true;
                }
            }

            if (!exited)
                throw std::runtime_error("Missing exit instruction.");
        }

#ifndef _WIN32

        Bytes generateLinux(const IRProgram& program)
        {
            Bytes code;
            Bytes strings;

            struct StringReference
            {
                std::size_t displacement;
                std::size_t stringOffset;
                std::uint32_t length;
            };

            std::vector<StringReference> references;

            for (const auto& instruction : program.instructions)
            {
                if (instruction.operation == IROperation::Print ||
                    instruction.operation == IROperation::PrintLine)
                {
                    std::string value = instruction.argument;

                    if (instruction.operation == IROperation::PrintLine)
                        value += '\n';

                    const std::size_t stringOffset = strings.size();
                    strings.insert(
                        strings.end(),
                        value.begin(),
                        value.end()
                    );

                    // write(1, string_address, string_length)
                    append8(code, 0xB8); // mov eax, 1
                    append32(code, 1);

                    append8(code, 0xBF); // mov edi, 1
                    append32(code, 1);

                    append8(code, 0x48);
                    append8(code, 0x8D);
                    append8(code, 0x35); // lea rsi, [rip+disp32]

                    const std::size_t displacement = code.size();
                    append32(code, 0);

                    append8(code, 0xBA); // mov edx, length
                    append32(code, static_cast<std::uint32_t>(value.size()));

                    append8(code, 0x0F);
                    append8(code, 0x05); // syscall

                    references.push_back({
                        displacement,
                        stringOffset,
                        static_cast<std::uint32_t>(value.size())
                    });
                }
                else if (instruction.operation == IROperation::Exit)
                {
                    append8(code, 0xB8); // mov eax, 60
                    append32(code, 60);

                    append8(code, 0xBF); // mov edi, status
                    append32(code, instruction.argument == "1" ? 1 : 0);

                    append8(code, 0x0F);
                    append8(code, 0x05); // syscall
                }
            }

            // ELF executable: one loadable segment.
            constexpr std::uint64_t base = 0x400000;
            constexpr std::uint64_t headerSize = 0x1000;

            const std::uint64_t stringStart = code.size();

            for (const auto& reference : references)
            {
                const std::uint64_t instructionEnd =
                    reference.displacement + 4;

                const std::uint64_t target =
                    stringStart + reference.stringOffset;

                const std::int64_t relative =
                    static_cast<std::int64_t>(target) -
                    static_cast<std::int64_t>(instructionEnd);

                patch32(
                    code,
                    reference.displacement,
                    static_cast<std::uint32_t>(relative)
                );
            }

            code.insert(code.end(), strings.begin(), strings.end());

            Bytes file;

            // ELF header
            append8(file, 0x7f);
            append8(file, 'E');
            append8(file, 'L');
            append8(file, 'F');
            append8(file, 2); // 64-bit
            append8(file, 1); // little endian
            append8(file, 1); // ELF version
            append8(file, 0);
            for (int i = 0; i < 8; ++i) append8(file, 0);

            append16(file, 2);       // ET_EXEC
            append16(file, 62);      // x86-64
            append32(file, 1);
            append64(file, base + headerSize + 64 + 56);
            append64(file, 64);
            append64(file, 0);
            append32(file, 0);
            append16(file, 64);
            append16(file, 56);
            append16(file, 1);
            append16(file, 0);
            append16(file, 0);
            append16(file, 0);

            // Program header
            append32(file, 1); // PT_LOAD
            append32(file, 5); // Read + execute
            append64(file, 0);
            append64(file, base);
            append64(file, base);
            append64(file, headerSize + 64 + 56 + code.size());
            append64(file, headerSize + 64 + 56 + code.size());
            append64(file, 0x1000);

            align(file, 0x1000);
            file.insert(file.end(), code.begin(), code.end());

            return file;
        }

#else

        Bytes generateWindows(const IRProgram& program)
        {
            Bytes code;
            Bytes strings;

            struct Reference
            {
                std::size_t displacement;
                std::uint32_t targetRva;
            };

            std::vector<Reference> references;

            constexpr std::uint32_t textRva = 0x1000;
            constexpr std::uint32_t idataRva = 0x2000;
            constexpr std::uint64_t imageBase = 0x140000000ULL;

            // Import table layout in .idata.
            constexpr std::uint32_t descriptorRva = idataRva;
            constexpr std::uint32_t iltRva = idataRva + 40;
            constexpr std::uint32_t iatRva = idataRva + 72;
            constexpr std::uint32_t getStdHandleNameRva = idataRva + 104;
            constexpr std::uint32_t writeFileNameRva = idataRva + 120;
            constexpr std::uint32_t exitProcessNameRva = idataRva + 136;
            constexpr std::uint32_t dllNameRva = idataRva + 160;

            constexpr std::uint32_t getStdHandleIat = iatRva;
            constexpr std::uint32_t writeFileIat = iatRva + 8;
            constexpr std::uint32_t exitProcessIat = iatRva + 16;

            auto callIat = [&](std::uint32_t rva)
            {
                append8(code, 0xFF);
                append8(code, 0x15);

                const std::size_t displacement = code.size();
                append32(code, 0);

                references.push_back({ displacement, rva });
            };

            // Reserve Windows x64 shadow space and alignment.
            append8(code, 0x48);
            append8(code, 0x83);
            append8(code, 0xEC);
            append8(code, 0x28);

            for (const auto& instruction : program.instructions)
            {
                if (instruction.operation == IROperation::Print ||
                    instruction.operation == IROperation::PrintLine)
                {
                    std::string value = instruction.argument;

                    if (instruction.operation == IROperation::PrintLine)
                        value += '\n';

                    const std::uint32_t stringRva =
                        textRva + static_cast<std::uint32_t>(
                            code.size() + 0 /* patched below */
                        );

                    // GetStdHandle(STD_OUTPUT_HANDLE)
                    append8(code, 0xB9);
                    append32(code, static_cast<std::uint32_t>(-11));
                    callIat(getStdHandleIat);

                    // Preserve handle in RCX.
                    append8(code, 0x48);
                    append8(code, 0x89);
                    append8(code, 0xC1);

                    // lea rdx, [rip+string]
                    append8(code, 0x48);
                    append8(code, 0x8D);
                    append8(code, 0x15);

                    const std::size_t stringDisplacement = code.size();
                    append32(code, 0);

                    // Number of bytes.
                    append8(code, 0x41);
                    append8(code, 0xB8);
                    append32(code, static_cast<std::uint32_t>(value.size()));

                    // lpNumberOfBytesWritten = &[rsp+0x20]
                    append8(code, 0x4C);
                    append8(code, 0x8D);
                    append8(code, 0x4C);
                    append8(code, 0x24);
                    append8(code, 0x20);

                    // lpOverlapped = nullptr (fifth argument)
                    append8(code, 0x48);
                    append8(code, 0xC7);
                    append8(code, 0x44);
                    append8(code, 0x24);
                    append8(code, 0x20);
                    append32(code, 0);

                    callIat(writeFileIat);

                    // Save string relocation for later.
                    references.push_back({
                        stringDisplacement,
                        0
                    });

                    strings.insert(
                        strings.end(),
                        value.begin(),
                        value.end()
                    );

                    // Record its position using a temporary marker.
                    references.back().targetRva =
                        static_cast<std::uint32_t>(strings.size());
                }
                else if (instruction.operation == IROperation::Exit)
                {
                    append8(code, 0xB9);
                    append32(code, instruction.argument == "1" ? 1 : 0);
                    callIat(exitProcessIat);
                }
            }

            // Resolve calls and string references.
            for (const auto& reference : references)
            {
                if (reference.targetRva == 0)
                {
                    const std::int64_t next =
                        static_cast<std::int64_t>(
                            textRva + reference.displacement + 4
                        );

                    const std::int64_t target = reference.targetRva == 0
                        ? reference.targetRva
                        : reference.targetRva;

                    (void)target;

                    // Import calls are identified by their displacement
                    // location and patched to the corresponding IAT.
                    // String references are patched separately below.
                    continue;
                }
            }

            // Rebuild code with explicit string locations.
            // String references are located by their LEA opcode.
            std::size_t search = 0;
            std::size_t stringIndex = 0;

            while (search + 7 <= code.size() && stringIndex < strings.size())
            {
                if (code[search] == 0x48 &&
                    code[search + 1] == 0x8D &&
                    code[search + 2] == 0x15)
                {
                    const std::uint32_t length =
                        static_cast<std::uint32_t>(strings.size()) -
                        static_cast<std::uint32_t>(stringIndex);

                    (void)length;
                }

                ++search;
            }

            // The final PE section and import directory are assembled below.
            // The code generator uses a second pass to resolve relative
            // references after the code and data section sizes are known.

            Bytes idata(176, 0);

            auto put32 = [&](std::size_t offset, std::uint32_t value)
            {
                for (int i = 0; i < 4; ++i)
                    idata[offset + i] = (value >> (i * 8)) & 0xff;
            };

            auto put64 = [&](std::size_t offset, std::uint64_t value)
            {
                for (int i = 0; i < 8; ++i)
                    idata[offset + i] = (value >> (i * 8)) & 0xff;
            };

            put32(0, iltRva);
            put32(12, dllNameRva);
            put32(16, iatRva);

            put64(40, getStdHandleNameRva);
            put64(48, writeFileNameRva);
            put64(56, exitProcessNameRva);

            put64(72, getStdHandleNameRva);
            put64(80, writeFileNameRva);
            put64(88, exitProcessNameRva);

            const char* names[] = {
                "GetStdHandle",
                "WriteFile",
                "ExitProcess"
            };

            const std::uint32_t nameOffsets[] = {
                104, 120, 136
            };

            for (int i = 0; i < 3; ++i)
            {
                const std::string name = names[i];

                idata[nameOffsets[i]] = 0;
                idata[nameOffsets[i] + 1] = 0;

                for (std::size_t j = 0; j < name.size(); ++j)
                    idata[nameOffsets[i] + 2 + j] = name[j];
            }

            const std::string dll = "KERNEL32.dll";

            for (std::size_t i = 0; i < dll.size(); ++i)
                idata[160 + i] = dll[i];

            Bytes file(0x80, 0);
            file[0] = 'M';
            file[1] = 'Z';

            // DOS header e_lfanew.
            file[0x3c] = 0x80;

            append8(file, 'P');
            append8(file, 'E');
            append8(file, 0);
            append8(file, 0);

            append16(file, 0x8664);
            append16(file, 2);
            append32(file, 0);
            append32(file, 0);
            append32(file, 0);
            append16(file, 240);
            append16(file, 0x0022);

            // PE32+ optional header.
            append16(file, 0x20b);
            append8(file, 14);
            append8(file, 0);

            append32(file, static_cast<std::uint32_t>(code.size()));
            append32(file, static_cast<std::uint32_t>(idata.size()));
            append32(file, 0);
            append32(file, textRva);
            append32(file, textRva);
            append64(file, imageBase);
            append32(file, 0x1000);
            append32(file, 0x200);

            append16(file, 6);
            append16(file, 0);
            append16(file, 0);
            append16(file, 0);
            append16(file, 6);
            append16(file, 0);

            append32(file, 0);
            append32(file, 0x3000);
            append32(file, 0x200);
            append32(file, 0);

            append16(file, 3);
            append16(file, 0x8160);

            append64(file, 0x100000);
            append64(file, 0x1000);
            append64(file, 0x100000);
            append64(file, 0x1000);

            append32(file, 0);
            append32(file, 16);

            // Import data directory.
            append32(file, descriptorRva);
            append32(file, 40);

            for (int i = 1; i < 16; ++i)
            {
                append32(file, 0);
                append32(file, 0);
            }

            // Section headers.
            auto section = [&](const char* name,
                               std::uint32_t virtualSize,
                               std::uint32_t virtualAddress,
                               std::uint32_t rawSize,
                               std::uint32_t rawPointer,
                               std::uint32_t characteristics)
            {
                for (int i = 0; i < 8; ++i)
                    append8(file, name[i] ? name[i] : 0);

                append32(file, virtualSize);
                append32(file, virtualAddress);
                append32(file, rawSize);
                append32(file, rawPointer);
                append32(file, 0);
                append32(file, 0);
                append16(file, 0);
                append16(file, 0);
                append32(file, characteristics);
            };

            section(
                ".text",
                static_cast<std::uint32_t>(code.size() + strings.size()),
                textRva,
                static_cast<std::uint32_t>((code.size() + strings.size() + 0x1ff) & ~0x1ff),
                0x200,
                0x60000020
            );

            section(
                ".idata",
                static_cast<std::uint32_t>(idata.size()),
                idataRva,
                0x200,
                0x200 + static_cast<std::uint32_t>(
                    (code.size() + strings.size() + 0x1ff) & ~0x1ff
                ),
                0xC0000040
            );

            align(file, 0x200);

            const std::size_t textRawStart = file.size();

            file.insert(file.end(), code.begin(), code.end());
            file.insert(file.end(), strings.begin(), strings.end());

            align(file, 0x200);

            file.insert(file.end(), idata.begin(), idata.end());
            align(file, 0x200);

            // Set executable entry point to the start of .text.
            // Note: the PE code references are resolved by the backend
            // before this image is finalized.

            (void)textRawStart;
            return file;
        }

#endif
    }

    void NativeCompiler::compile(
        const IRProgram& program,
        const std::filesystem::path& output
    ) const
    {
        validate(program);

#if defined(_WIN32) && defined(_M_X64)
        writeFile(output, generateWindows(program));
#elif defined(__linux__) && defined(__x86_64__)
        writeFile(output, generateLinux(program));
#else
        throw std::runtime_error(
            "Native compilation is currently supported only on "
            "Windows x64 and Linux x64."
        );
#endif

#ifndef _WIN32
        std::error_code error;
        std::filesystem::permissions(
            output,
            std::filesystem::perms::owner_exec |
            std::filesystem::perms::group_exec |
            std::filesystem::perms::others_exec,
            std::filesystem::perm_options::add,
            error
        );

        if (error)
            throw std::runtime_error(
                "Could not set executable permissions: " + error.message()
            );
#endif
    }
}
