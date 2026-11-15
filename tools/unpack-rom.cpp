// Expand the USA cartridge's boot stream and Midway File System archive.
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "xg1codec.h"

namespace {
namespace fs = std::filesystem;
using Xg1::Bytes;

constexpr std::size_t kBootHeader = 0x14a0;
constexpr std::size_t kBootRomOffset = 0x1000;
constexpr std::size_t kBootRamGap = 0x4a0;
constexpr std::size_t kMfsCount = 0x7a2df0;
constexpr std::size_t kMfsTable = 0x7a2dfc;

using Xg1::readWord;

std::uint32_t word(const Bytes &data, std::size_t offset) {
    return readWord(data, offset);
}

Bytes read_file(const fs::path &path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("cannot open " + path.string());
    }
    return Bytes(std::istreambuf_iterator<char>(input), {});
}

void write_file(const fs::path &path, const Bytes &data) {
    std::ofstream output(path, std::ios::binary);
    if (!output || !output.write(reinterpret_cast<const char *>(data.data()), data.size())) {
        throw std::runtime_error("cannot write " + path.string());
    }
}

Xg1::Decoded decompress(const Bytes &rom, std::size_t start, std::size_t size) {
    return Xg1::decompressLzss(rom, start, size);
}

void check_magic(const Bytes &rom, std::size_t offset) {
    if (word(rom, offset) != 0x4c5a5353) {
        throw std::runtime_error("missing LZSS header");
    }
}

void unpack(const Bytes &rom, const fs::path &out) {
    if (rom.size() != 0x800000 || word(rom, 0) != 0x80371240 || word(rom, 0x3b) != 0x4e454745) {
        throw std::runtime_error("expected an 8 MiB big-endian NEGE cartridge");
    }
    fs::create_directories(out);
    check_magic(rom, kBootHeader + 0xc);
    auto boot =
        decompress(rom, kBootHeader + word(rom, kBootHeader + 8), word(rom, kBootHeader + 0x10))
            .bytes;
    if (word(boot, 0) != 0x3c1d803f) {
        throw std::runtime_error("unexpected boot code");
    }
    write_file(out / "extreme-g.boot.bin", boot);
    Bytes bootram(rom.begin() + kBootRomOffset, rom.begin() + kBootRomOffset + kBootRamGap);
    bootram.insert(bootram.end(), boot.begin(), boot.end());
    write_file(out / "extreme-g.bootram.bin", bootram);
    Bytes extended = rom;
    if (extended.size() < kBootHeader + boot.size()) {
        extended.resize(kBootHeader + boot.size());
    }
    std::copy(boot.begin(), boot.end(), extended.begin() + kBootHeader);
    write_file(out / "extreme-g.extended.z64", extended);

    // The complete loaded code image: the boot stub, the LZSS region, and the LZHUF region the game
    // loads itself. The data of the program is read from it by offset.
    auto overlayOffset = word(rom, kBootHeader - 8);
    auto overlay = Xg1::Lzhuf::decompress(rom, overlayOffset + 4, word(rom, overlayOffset)).bytes;
    Bytes image = bootram;
    image.insert(image.end(), overlay.begin(), overlay.end());
    write_file(out / "xg1-us-image.bin", image);

    std::size_t count = word(rom, kMfsCount);
    if (count != 50 || kMfsTable + count * 16 > rom.size()) {
        throw std::runtime_error("unexpected MFS directory");
    }
    std::size_t first = word(rom, kMfsCount + 8);
    struct Entry {
        std::size_t size, compressed, end;
    };
    std::vector<Entry> entries;
    for (std::size_t i = 0; i < count; ++i) {
        auto offset = kMfsTable + i * 16;
        check_magic(rom, offset);
        entries.push_back({word(rom, offset + 4), word(rom, offset + 8), word(rom, offset + 12)});
    }
    std::size_t table_end = kMfsTable + count * 16;
    std::size_t best_base = 0;
    std::size_t best_padding = SIZE_MAX;
    for (std::size_t base = table_end - first - 0x20; base < table_end - first + 0x40; ++base) {
        if (base + first < table_end) {
            continue;
        }
        std::size_t padding = 0;
        bool valid = true;
        for (std::size_t i = 0; i < count; ++i) {
            std::size_t start = i ? entries[i - 1].end : first;
            try {
                auto decoded = decompress(rom, base + start, entries[i].size);
                if (i + 1 < count) {
                    auto slot = entries[i].end - start;
                    if (decoded.consumed > slot) {
                        valid = false;
                        break;
                    }
                    padding += slot - decoded.consumed;
                }
            } catch (const std::exception &) {
                valid = false;
                break;
            }
        }
        if (valid && padding < best_padding) {
            best_padding = padding;
            best_base = base;
        }
    }
    if (best_padding == SIZE_MAX) {
        throw std::runtime_error("cannot locate MFS data");
    }
    auto files = out / "extreme-g.files";
    fs::create_directories(files);
    std::ofstream manifest(files / "manifest.txt");
    if (!manifest) {
        throw std::runtime_error("cannot write MFS manifest");
    }
    manifest << "# idx  rom_off   dec_size  cmp_size  filename\n";
    for (std::size_t i = 0; i < count; ++i) {
        auto offset = best_base + (i ? entries[i - 1].end : first);
        auto decoded = decompress(rom, offset, entries[i].size);
        std::ostringstream name;
        name << "file_" << std::setfill('0') << std::setw(2) << i << '_' << std::uppercase
             << std::hex << std::setw(7) << offset << ".bin";
        write_file(files / name.str(), decoded.bytes);
        manifest << std::dec << std::setfill(' ') << std::setw(4) << i << "  0x"
                 << std::setfill('0') << std::uppercase << std::hex << std::setw(7) << offset
                 << "  0x" << std::setfill(' ') << std::setw(7) << entries[i].size << " 0x"
                 << std::setw(7) << entries[i].compressed << ' ' << name.str() << '\n';
    }
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 3) {
        std::cerr << "usage: unpack-rom original.z64 output-directory\n";
        return 2;
    }
    try {
        unpack(read_file(argv[1]), argv[2]);
    } catch (const std::exception &error) {
        std::cerr << "unpack-rom: " << error.what() << '\n';
        return 1;
    }
}
