// Pack the program linked at its retail addresses into an 8 MiB cartridge, as the original build
// did. The boot code is stored as is at 0x1000, where the IPL3 loads it. .main follows as an LZSS
// stream, which the boot routine expands in place before it starts the game. .overlay follows as
// the LZHUF stream that the game expands itself. The original cartridge supplies the header, the
// IPL3, and the assets. Without it, they are zero.
#include <algorithm>
#include <array>
#include <cstdlib>
#include <exception>
#include <format>
#include <iostream>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#include <argparse/argparse.hpp>
#include <spdlog/spdlog.h>

#include "cartridge.h"
#include "elfobject.h"
#include "fileio.h"
#include "logging.h"
#include "xg1codec.h"

namespace {

using namespace Tools;
using Bytes = std::vector<std::uint8_t>;

constexpr int kUsageErrorStatus = 2;
constexpr std::size_t kLzssHeaderOffset = 0x14a0;
constexpr std::uint32_t kLzssHeaderBytes = 0x18;
constexpr std::uint32_t kLzssHeaderFirstWord = 1;
constexpr std::uint32_t kLzssMagic = 0x4c5a5353;

struct Program {
    Common::ElfObject elf;

    [[nodiscard]] std::expected<std::uint32_t, Common::Error> symbol(std::string_view name) const {
        const auto found = std::ranges::find(elf.symbols(), name, &Common::ElfSymbol::name);
        if (found == elf.symbols().end()) {
            return std::unexpected(
                Common::Error{Common::ErrorCode::InvalidInput,
                              std::format("The program does not define {}.", name)});
        }
        return found->value;
    }

    [[nodiscard]] std::expected<std::span<const std::uint8_t>, Common::Error>
    section(std::string_view name) const {
        const auto index = elf.findSection(name);
        if (!index) {
            return std::unexpected(
                Common::Error{Common::ErrorCode::InvalidInput,
                              std::format("The program has no {} section.", name)});
        }
        return elf.contents(*index);
    }
};

std::unexpected<Common::Error> invalid(std::string message) {
    return std::unexpected(Common::Error{Common::ErrorCode::InvalidInput, std::move(message)});
}

std::expected<Bytes, Common::Error> pack(const std::optional<Bytes> &original,
                                         const Program &program) {
    const auto boot = program.section(".boot");
    const auto main = program.section(".main");
    const auto overlay = program.section(".overlay");
    const auto pointer = program.symbol("kSecondaryRuntimeCompressedRomOffset");
    const auto copyBytes = program.symbol("g_nBootImageCopyBytes");
    const auto bootAddress = program.symbol("ramMain");
    if (!boot) {
        return std::unexpected(boot.error());
    }
    if (!main) {
        return std::unexpected(main.error());
    }
    if (!overlay) {
        return std::unexpected(overlay.error());
    }
    if (!pointer) {
        return std::unexpected(pointer.error());
    }
    if (!copyBytes) {
        return std::unexpected(copyBytes.error());
    }
    if (!bootAddress) {
        return std::unexpected(bootAddress.error());
    }
    if (Common::kBootRomOffset + boot->size() != kLzssHeaderOffset) {
        return invalid(std::format("The boot code is {:#x} bytes, not {:#x}.",
                                   boot->size(),
                                   kLzssHeaderOffset - Common::kBootRomOffset));
    }
    Bytes bootBytes(boot->begin(), boot->end());
    // The word is image data that only the original cartridge supplies.
    if (!original) {
        Xg1::writeWord(bootBytes, *pointer - *bootAddress, kLzssHeaderOffset + *copyBytes);
    }
    const std::size_t overlayOffset = Common::readBigEndian32(bootBytes, *pointer - *bootAddress);
    if (overlayOffset - kLzssHeaderOffset != *copyBytes) {
        return invalid(std::format("The boot routine copies {:#x} bytes, but the LZSS slot is "
                                   "{:#x} bytes.",
                                   *copyBytes,
                                   overlayOffset - kLzssHeaderOffset));
    }
    const std::size_t assetsOffset =
        original ? Common::originalAssetsOffset(*original) : Common::kOriginalCartridgeSize;

    const Bytes mainBytes(main->begin(), main->end());
    const Bytes lzss = Xg1::compressLzss(mainBytes);
    if (Xg1::decompressLzss(lzss, 0, mainBytes.size()).bytes != mainBytes) {
        return invalid("The LZSS stream of .main does not expand to .main.");
    }
    const std::size_t lzssEnd = kLzssHeaderOffset + kLzssHeaderBytes + lzss.size();
    if (lzssEnd > overlayOffset) {
        return invalid(
            std::format("The LZSS stream ends at {:#x}, after the LZHUF stream at {:#x}.",
                        lzssEnd,
                        overlayOffset));
    }
    const Bytes overlayBytes(overlay->begin(), overlay->end());
    const Bytes lzhuf = Xg1::Lzhuf::compress(overlayBytes);
    if (Xg1::Lzhuf::decompress(lzhuf, 0, overlayBytes.size()).bytes != overlayBytes) {
        return invalid("The LZHUF stream of .overlay does not expand to .overlay.");
    }
    const std::size_t lzhufEnd = overlayOffset + 4 + lzhuf.size();
    if (lzhufEnd > assetsOffset) {
        return invalid(std::format(
            "The LZHUF stream ends at {:#x}, after the assets at {:#x}.", lzhufEnd, assetsOffset));
    }

    Bytes rom = original ? *original : Bytes(Common::kOriginalCartridgeSize);
    std::fill(rom.begin() + Common::kBootRomOffset,
              rom.begin() + static_cast<std::ptrdiff_t>(assetsOffset),
              0);
    std::ranges::copy(bootBytes, rom.begin() + Common::kBootRomOffset);
    for (const auto [index, value] : std::array{kLzssHeaderFirstWord,
                                                0U,
                                                kLzssHeaderBytes,
                                                kLzssMagic,
                                                static_cast<std::uint32_t>(mainBytes.size()),
                                                static_cast<std::uint32_t>(lzss.size())} |
                                         std::views::enumerate) {
        Xg1::writeWord(rom, kLzssHeaderOffset + static_cast<std::size_t>(index) * 4, value);
    }
    std::ranges::copy(lzss, rom.begin() + kLzssHeaderOffset + kLzssHeaderBytes);
    Xg1::writeWord(rom, overlayOffset, static_cast<std::uint32_t>(overlayBytes.size()));
    std::ranges::copy(lzhuf, rom.begin() + static_cast<std::ptrdiff_t>(overlayOffset) + 4);
    Common::writeCic6102Checksum(rom);
    spdlog::debug("LZSS stream {:#x} bytes, LZHUF stream {:#x} bytes.", lzss.size(), lzhuf.size());
    return rom;
}

} // namespace

int main(int argc, char *argv[]) {
    argparse::ArgumentParser parser("pack-rom", "", argparse::default_arguments::help);
    parser.add_description("Pack a program linked at its retail addresses into an 8 MiB cartridge "
                           "with the compressed code streams of the original.");
    parser.add_argument("--original")
        .help("Original USA cartridge, in .z64 order. Without it, the header, the IPL3, and the "
              "assets are zero.");
    parser.add_argument("program").help("Program linked with rom/us/xg1-us.ld.");
    parser.add_argument("output_rom").help("Cartridge to write.");
    parser.add_argument("--debug").help("Enable debug logging.").flag();
    try {
        parser.parse_args(argc, argv);
    } catch (const std::exception &e) {
        std::cerr << parser.usage() << "\npack-rom: error: " << e.what() << '\n';
        return kUsageErrorStatus;
    }
    Common::setupLogging(parser.get<bool>("--debug"));
    std::optional<Bytes> original;
    if (const auto path = parser.present("--original")) {
        auto read = Common::readFile(*path);
        if (!read) {
            spdlog::error("{}", read.error().message);
            return EXIT_FAILURE;
        }
        if (const auto checked = Common::checkOriginalCartridge(*read); !checked) {
            spdlog::error("{}", checked.error().message);
            return EXIT_FAILURE;
        }
        original = std::move(*read);
    }
    auto elfBytes = Common::readFile(parser.get<std::string>("program"));
    if (!elfBytes) {
        spdlog::error("{}", elfBytes.error().message);
        return EXIT_FAILURE;
    }
    auto elf = Common::ElfObject::parse(std::move(*elfBytes));
    if (!elf) {
        spdlog::error("{}", elf.error().message);
        return EXIT_FAILURE;
    }
    const auto rom = pack(original, Program{std::move(*elf)});
    if (!rom) {
        spdlog::error("Packing failed. {}", rom.error().message);
        return EXIT_FAILURE;
    }
    if (const auto written = Common::writeFile(parser.get<std::string>("output_rom"), *rom);
        !written) {
        spdlog::error("{}", written.error().message);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
