#include "cartridge.h"

#include <bit>

#include "elfobject.h"
#include "xg1codec.h"

namespace Tools::Common {

namespace {

constexpr std::uint32_t kBigEndianMagic = 0x80371240;
constexpr std::uint32_t kGameCode = 0x4e454745;
constexpr std::size_t kGameCodeOffset = 0x3b;
constexpr std::uint32_t kCic6102Seed = 0xf8ca4ddc;
constexpr std::size_t kChecksumEnd = 0x101000;
constexpr std::size_t kChecksumFirstWord = 0x10;
constexpr std::size_t kChecksumSecondWord = 0x14;

} // namespace

std::expected<void, Error> checkOriginalCartridge(std::span<const std::uint8_t> rom) {
    if (rom.size() != kOriginalCartridgeSize || readBigEndian32(rom, 0) != kBigEndianMagic ||
        readBigEndian32(rom, kGameCodeOffset) != kGameCode) {
        return std::unexpected(
            Error{ErrorCode::InvalidInput, "Expected an 8 MiB big-endian NEGE cartridge."});
    }
    return {};
}

std::size_t originalAssetsOffset(const std::vector<std::uint8_t> &rom) {
    const auto streamOffset = Xg1::readWord(rom, kOverlayStreamPointer);
    const auto streamSize = Xg1::readWord(rom, streamOffset);
    return streamOffset + 4 + Xg1::Lzhuf::decompress(rom, streamOffset + 4, streamSize).consumed;
}

void writeCic6102Checksum(std::vector<std::uint8_t> &rom) {
    std::uint32_t t1 = kCic6102Seed;
    std::uint32_t t2 = kCic6102Seed;
    std::uint32_t t3 = kCic6102Seed;
    std::uint32_t t4 = kCic6102Seed;
    std::uint32_t t5 = kCic6102Seed;
    std::uint32_t t6 = kCic6102Seed;
    for (std::size_t offset = kBootRomOffset; offset < kChecksumEnd; offset += 4) {
        const std::uint32_t value = Xg1::readWord(rom, offset);
        if (t6 + value < t6) {
            ++t4;
        }
        t6 += value;
        t3 ^= value;
        const std::uint32_t rotated = std::rotl(value, static_cast<int>(value & 31));
        t5 += rotated;
        t2 ^= t2 > value ? rotated : t6 ^ value;
        t1 += t5 ^ value;
    }
    Xg1::writeWord(rom, kChecksumFirstWord, t6 ^ t4 ^ t3);
    Xg1::writeWord(rom, kChecksumSecondWord, t5 ^ t2 ^ t1);
}

} // namespace Tools::Common
