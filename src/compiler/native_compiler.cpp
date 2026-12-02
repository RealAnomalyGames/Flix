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
            constexpr std::uint32_t textRva = 0x1000;
            constexpr std::uint32_t idataRva = 0x2000;

            constexpr std::uint32_t iltOffset = 40;
            constexpr std::uint32_t iatOffset = 72;

            constexpr std::uint32_t getStdHandleNameOffset = 104;
            constexpr std::uint32_t writeFileNameOffset = 120;
            constexpr std::uint32_t exitProcessNameOffset = 136;
            constexpr std::uint32_t dllNameOffset = 152;

            constexpr std::uint64_t imageBase = 0x140000000ULL;

            constexpr std::uint32_t fileAlignment = 0x200;
            constexpr std::uint32_t sectionAlignment = 0x1000;

            auto alignValue = [](std::uint32_t value,
                                 std::uint32_t boundary)
            {
                return (value + boundary - 1) & ~(boundary - 1);
            };

            Bytes code;
            Bytes strings;

            struct RelativeReference
            {
                std::size_t displacementOffset;
                std::uint32_t targetRva;
            };

            struct StringReference
            {
                std::size_t displacementOffset;
                std::size_t stringOffset;
            };

            std::vector<RelativeReference> importReferences;
            std::vector<StringReference> stringReferences;

            auto emitIatCall = [&](std::uint32_t iatRva)
            {
                append8(code, 0xFF);
                append8(code, 0x15);

                const std::size_t displacement = code.size();
                append32(code, 0);

                importReferences.push_back({
                    displacement,
                    iatRva
                });
            };

            auto emitStringAddress = [&](const std::string& value)
            {
                const std::size_t stringOffset = strings.size();

                strings.insert(
                    strings.end(),
                    value.begin(),
                    value.end()
                );

                append8(code, 0x48);
                append8(code, 0x8D);
                append8(code, 0x15);

                const std::size_t displacement = code.size();
                append32(code, 0);

                stringReferences.push_back({
                    displacement,
                    stringOffset
                });
            };

            // Reserve Windows x64 shadow space and maintain
            // 16-byte stack alignment before API calls.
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
                    {
                        value += '\n';
                    }

                    // GetStdHandle(STD_OUTPUT_HANDLE)
                    append8(code, 0xB9);
                    append32(code, static_cast<std::uint32_t>(-11));

                    emitIatCall(idataRva + iatOffset);

                    // RCX = returned standard output handle.
                    append8(code, 0x48);
                    append8(code, 0x89);
                    append8(code, 0xC1);

                    // RDX = address of string.
                    emitStringAddress(value);

                    // R8D = number of bytes to write.
                    append8(code, 0x41);
                    append8(code, 0xB8);
                    append32(
                        code,
                        static_cast<std::uint32_t>(value.size())
                    );

                    // R9 = pointer to bytes-written variable.
                    append8(code, 0x4C);
                    append8(code, 0x8D);
                    append8(code, 0x4C);
                    append8(code, 0x24);
                    append8(code, 0x18);

                    // Fifth argument (lpOverlapped) = nullptr.
                    append8(code, 0x48);
                    append8(code, 0xC7);
                    append8(code, 0x44);
                    append8(code, 0x24);
                    append8(code, 0x20);
                    append32(code, 0);

                    // WriteFile(...)
                    emitIatCall(idataRva + iatOffset + 8);
                }
                else if (instruction.operation == IROperation::Exit)
                {
                    // ExitProcess(status)
                    append8(code, 0xB9);
                    append32(
                        code,
                        instruction.argument == "1" ? 1 : 0
                    );

                    emitIatCall(idataRva + iatOffset + 16);
                }
            }

            // Resolve references to the import address table.
            for (const auto& reference : importReferences)
            {
                const std::int64_t instructionEnd =
                    static_cast<std::int64_t>(
                        textRva + reference.displacementOffset + 4
                    );

                const std::int64_t displacement =
                    static_cast<std::int64_t>(reference.targetRva) -
                    instructionEnd;

                patch32(
                    code,
                    reference.displacementOffset,
                    static_cast<std::uint32_t>(displacement)
                );
            }

            // Resolve references to embedded strings.
            const std::uint32_t stringStart =
                textRva + static_cast<std::uint32_t>(code.size());

            for (const auto& reference : stringReferences)
            {
                const std::int64_t instructionEnd =
                    static_cast<std::int64_t>(
                        textRva + reference.displacementOffset + 4
                    );

                const std::int64_t target =
                    static_cast<std::int64_t>(
                        stringStart + reference.stringOffset
                    );

                patch32(
                    code,
                    reference.displacementOffset,
                    static_cast<std::uint32_t>(target - instructionEnd)
                );
            }

            // Append strings after machine code.
            code.insert(
                code.end(),
                strings.begin(),
                strings.end()
            );

            // --------------------------------------------------
            // Import section
            // --------------------------------------------------

            Bytes idata(168, 0);

            auto put32 = [&](std::size_t offset, std::uint32_t value)
            {
                for (int i = 0; i < 4; ++i)
                {
                    idata.at(offset + i) =
                        static_cast<std::uint8_t>(
                            (value >> (i * 8)) & 0xFF
                        );
                }
            };

            auto put64 = [&](std::size_t offset, std::uint64_t value)
            {
                for (int i = 0; i < 8; ++i)
                {
                    idata.at(offset + i) =
                        static_cast<std::uint8_t>(
                            (value >> (i * 8)) & 0xFF
                        );
                }
            };

            const std::uint32_t getStdHandleHint =
                idataRva + getStdHandleNameOffset;

            const std::uint32_t writeFileHint =
                idataRva + writeFileNameOffset;

            const std::uint32_t exitProcessHint =
                idataRva + exitProcessNameOffset;

            // IMAGE_IMPORT_DESCRIPTOR
            put32(0, idataRva + iltOffset);
            put32(12, idataRva + dllNameOffset);
            put32(16, idataRva + iatOffset);

            // Import lookup table.
            put64(iltOffset, getStdHandleHint);
            put64(iltOffset + 8, writeFileHint);
            put64(iltOffset + 16, exitProcessHint);

            // Import address table.
            put64(iatOffset, getStdHandleHint);
            put64(iatOffset + 8, writeFileHint);
            put64(iatOffset + 16, exitProcessHint);

            auto putImportName = [&](std::uint32_t offset,
                                     const char* name)
            {
                idata.at(offset) = 0;
                idata.at(offset + 1) = 0;

                const std::string value(name);

                for (std::size_t i = 0; i < value.size(); ++i)
                {
                    idata.at(offset + 2 + i) =
                        static_cast<std::uint8_t>(value[i]);
                }
            };

            putImportName(
                getStdHandleNameOffset,
                "GetStdHandle"
            );

            putImportName(
                writeFileNameOffset,
                "WriteFile"
            );

            putImportName(
                exitProcessNameOffset,
                "ExitProcess"
            );

            const std::string dllName = "KERNEL32.dll";

            for (std::size_t i = 0; i < dllName.size(); ++i)
            {
                idata.at(dllNameOffset + i) =
                    static_cast<std::uint8_t>(dllName[i]);
            }

            const std::uint32_t textVirtualSize =
                static_cast<std::uint32_t>(code.size());

            const std::uint32_t idataVirtualSize =
                static_cast<std::uint32_t>(idata.size());

            const std::uint32_t textRawSize =
                alignValue(textVirtualSize, fileAlignment);

            const std::uint32_t idataRawSize =
                alignValue(idataVirtualSize, fileAlignment);

            const std::uint32_t textRawPointer = fileAlignment;

            const std::uint32_t idataRawPointer =
                textRawPointer + textRawSize;

            const std::uint32_t sizeOfImage =
                alignValue(
                    idataRva + idataVirtualSize,
                    sectionAlignment
                );

            // --------------------------------------------------
            // DOS header
            // --------------------------------------------------

            Bytes file(0x80, 0);

            file[0] = 'M';
            file[1] = 'Z';

            patch32(file, 0x3C, 0x80);

            append8(file, 'P');
            append8(file, 'E');
            append8(file, 0);
            append8(file, 0);

            // --------------------------------------------------
            // COFF header
            // --------------------------------------------------

            append16(file, 0x8664); // AMD64
            append16(file, 2);      // Sections
            append32(file, 0);      // Timestamp
            append32(file, 0);      // Symbol table
            append32(file, 0);      // Symbols
            append16(file, 240);    // Optional header size
            append16(file, 0x0022); // Executable, large address aware

            // --------------------------------------------------
            // PE32+ optional header
            // --------------------------------------------------

            append16(file, 0x020B);
            append8(file, 14);
            append8(file, 0);

            append32(file, textRawSize);
            append32(file, idataRawSize);
            append32(file, 0);

            append32(file, textRva); // Entry point
            append32(file, textRva); // Base of code
            append64(file, imageBase);

            append32(file, sectionAlignment);
            append32(file, fileAlignment);

            append16(file, 6);
            append16(file, 0);

            append16(file, 0);
            append16(file, 0);

            append16(file, 6);
            append16(file, 0);

            append32(file, 0);
            append32(file, sizeOfImage);
            append32(file, fileAlignment);
            append32(file, 0);

            append16(file, 3);      // Windows console
            append16(file, 0x0100); // NX compatible

            append64(file, 0x100000);
            append64(file, 0x1000);
            append64(file, 0x100000);
            append64(file, 0x1000);

            append32(file, 0);
            append32(file, 16);

            // Export directory.
            append32(file, 0);
            append32(file, 0);

            // Import directory.
            append32(file, idataRva);
            append32(file, 40);

            // Remaining data directories.
            for (int i = 2; i < 16; ++i)
            {
                append32(file, 0);
                append32(file, 0);
            }

            // --------------------------------------------------
            // Section headers
            // --------------------------------------------------

            auto appendSection = [&](const char* name,
                                     std::uint32_t virtualSize,
                                     std::uint32_t virtualAddress,
                                     std::uint32_t rawSize,
                                     std::uint32_t rawPointer,
                                     std::uint32_t characteristics)
            {
                for (int i = 0; i < 8; ++i)
                {
                    append8(
                        file,
                        name[i] ? static_cast<std::uint8_t>(name[i]) : 0
                    );
                }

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

            appendSection(
                ".text",
                textVirtualSize,
                textRva,
                textRawSize,
                textRawPointer,
                0x60000020
            );

            appendSection(
                ".idata",
                idataVirtualSize,
                idataRva,
                idataRawSize,
                idataRawPointer,
                0xC0000040
            );

            // The PE headers must occupy exactly 0x200 bytes.
            if (file.size() > fileAlignment)
            {
                throw std::runtime_error(
                    "PE headers exceed the configured file alignment."
                );
            }

            file.resize(fileAlignment, 0);

            // .text section.
            file.insert(file.end(), code.begin(), code.end());
            file.resize(
                textRawPointer + textRawSize,
                0
            );

            // .idata section.
            file.insert(file.end(), idata.begin(), idata.end());
            file.resize(
                idataRawPointer + idataRawSize,
                0
            );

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
