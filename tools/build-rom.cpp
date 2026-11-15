// Build a 16 MiB USA cartridge from the linked program and the data of the original cartridge.
// The original supplies its header, IPL3, and assets. The assets follow the two compressed code
// streams of the original, which the program replaces. The complete program image is written at
// the cartridge offset the program links against, and as much of its start as fits before the
// assets is written at 0x1000 for the IPL3 to load the boot code. The region that the game loads
// itself is LZHUF-compressed after the program, and the program's pointer to it is set.
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>

#include "xg1codec.h"

namespace {
using Xg1::Bytes;
using Xg1::readWord;
using Xg1::writeWord;

constexpr std::size_t kBootRomOffset = 0x1000;
constexpr std::size_t kOverlayPointer = 0x1498;
constexpr std::size_t kCartridgeSize = 0x1000000;

Bytes readFile(const char *path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error(std::string("cannot open ") + path);
    }
    return Bytes(std::istreambuf_iterator<char>(input), {});
}

std::uint16_t readHalf(const Bytes &data, std::size_t offset) {
    return std::uint16_t(readWord(data, offset) >> 16);
}

std::string cString(const Bytes &data, std::size_t offset) {
    std::string result;
    while (offset < data.size() && data[offset]) {
        result += char(data[offset++]);
    }
    return result;
}

struct Program {
    std::map<std::string, std::uint32_t> symbols;
    std::map<std::uint32_t, Bytes> sections;
};

// Read the symbols and the allocated PROGBITS sections of a big-endian ELF32 executable.
Program readProgram(const Bytes &elf) {
    if (elf.size() < 0x34 || readWord(elf, 0) != 0x7f454c46 || elf[4] != 1 || elf[5] != 2) {
        throw std::runtime_error("expected a big-endian ELF32 program");
    }
    Program program;
    const auto table = readWord(elf, 0x20);
    const auto entrySize = readHalf(elf, 0x2e);
    const auto count = readHalf(elf, 0x30);
    auto header = [&](std::size_t index) { return table + index * entrySize; };
    for (std::size_t i = 0; i < count; ++i) {
        const auto type = readWord(elf, header(i) + 4);
        const auto offset = readWord(elf, header(i) + 0x10);
        const auto size = readWord(elf, header(i) + 0x14);
        constexpr std::uint32_t kProgramBits = 1;
        constexpr std::uint32_t kSymbolTable = 2;
        constexpr std::uint32_t kAllocated = 2;
        if (type == kProgramBits && (readWord(elf, header(i) + 8) & kAllocated) && size) {
            program.sections[readWord(elf, header(i) + 0xc)] =
                Bytes(elf.begin() + offset, elf.begin() + offset + size);
        } else if (type == kSymbolTable) {
            const auto strings = readWord(elf, header(readWord(elf, header(i) + 0x18)) + 0x10);
            for (std::size_t symbol = offset; symbol + 16 <= offset + size; symbol += 16) {
                program.symbols[cString(elf, strings + readWord(elf, symbol))] =
                    readWord(elf, symbol + 4);
            }
        }
    }
    return program;
}

std::uint32_t symbol(const Program &program, const std::string &name) {
    const auto found = program.symbols.find(name);
    if (found == program.symbols.end()) {
        throw std::runtime_error("the program does not define " + name);
    }
    return found->second;
}

std::uint32_t rotate(std::uint32_t value, unsigned bits) {
    return bits ? (value << bits) | (value >> (32 - bits)) : value;
}

void writeChecksum(Bytes &rom) {
    std::uint32_t t1 = 0xf8ca4ddc, t2 = t1, t3 = t1, t4 = t1, t5 = t1, t6 = t1;
    for (std::size_t offset = 0x1000; offset < 0x101000; offset += 4) {
        auto value = readWord(rom, offset);
        if (t6 + value < t6) {
            ++t4;
        }
        t6 += value;
        t3 ^= value;
        auto rotated = rotate(value, value & 31);
        t5 += rotated;
        t2 ^= t2 > value ? rotated : t6 ^ value;
        t1 += t5 ^ value;
    }
    writeWord(rom, 0x10, t6 ^ t4 ^ t3);
    writeWord(rom, 0x14, t5 ^ t2 ^ t1);
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 4) {
        std::cerr << "usage: build-rom original.z64 program.elf output.z64\n";
        return 2;
    }
    try {
        const auto original = readFile(argv[1]);
        if (original.size() != 0x800000 || readWord(original, 0) != 0x80371240 ||
            readWord(original, 0x3b) != 0x4e454745) {
            throw std::runtime_error("expected an 8 MiB big-endian NEGE cartridge");
        }
        const auto streamOffset = readWord(original, kOverlayPointer);
        const auto streamSize = readWord(original, streamOffset);
        const auto assetsOffset =
            streamOffset + 4 +
            Xg1::Lzhuf::decompress(original, streamOffset + 4, streamSize).consumed;

        const auto program = readProgram(readFile(argv[2]));
        const auto start = symbol(program, "g_abProgramStart");
        const auto end = symbol(program, "g_abProgramEnd");
        const auto romOffset = symbol(program, "g_abProgramRomOffset");
        Bytes image(end - start);
        for (const auto &[address, bytes] : program.sections) {
            if (address < start || address - start + bytes.size() > image.size()) {
                throw std::runtime_error("a program section lies outside the loaded image");
            }
            std::copy(bytes.begin(), bytes.end(), image.begin() + (address - start));
        }
        const auto overlayStart = symbol(program, "g_adSecondaryRuntimeImage") - start;
        const auto overlaySize = symbol(program, "D_B8120");
        Bytes overlay(image.begin() + overlayStart, image.begin() + overlayStart + overlaySize);
        auto stream = Xg1::Lzhuf::compress(overlay);
        if (Xg1::Lzhuf::decompress(stream, 0, overlaySize).bytes != overlay) {
            throw std::runtime_error("LZHUF round trip failed");
        }
        const auto overlayRomOffset = (romOffset + image.size() + 0xf) & ~std::size_t(0xf);
        writeWord(image,
                  symbol(program, "kSecondaryRuntimeCompressedRomOffset") - start,
                  overlayRomOffset);
        if (romOffset < original.size() || overlayRomOffset + 4 + stream.size() > kCartridgeSize) {
            throw std::runtime_error("the program does not fit after the original cartridge data");
        }

        Bytes rom(kCartridgeSize, 0xff);
        std::copy_n(original.begin(), kBootRomOffset, rom.begin());
        std::copy(original.begin() + assetsOffset, original.end(), rom.begin() + assetsOffset);
        std::copy_n(image.begin(),
                    std::min<std::size_t>(image.size(), assetsOffset - kBootRomOffset),
                    rom.begin() + kBootRomOffset);
        std::copy(image.begin(), image.end(), rom.begin() + romOffset);
        writeWord(rom, overlayRomOffset, overlaySize);
        std::copy(stream.begin(), stream.end(), rom.begin() + overlayRomOffset + 4);
        writeChecksum(rom);

        std::ofstream output(argv[3], std::ios::binary);
        if (!output || !output.write(reinterpret_cast<const char *>(rom.data()), rom.size())) {
            throw std::runtime_error("cannot write output ROM");
        }
    } catch (const std::exception &error) {
        std::cerr << "build-rom: " << error.what() << '\n';
        return 1;
    }
}
