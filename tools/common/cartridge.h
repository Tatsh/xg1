#pragma once

/**
 * @file
 * Layout, validation, and checksum of the USA cartridge.
 */

#include <cstddef>
#include <cstdint>
#include <expected>
#include <span>
#include <vector>

#include "error.h"

namespace Tools::Common {

/** Size of the original USA cartridge. */
constexpr std::size_t kOriginalCartridgeSize = 0x800000;
/** Cartridge offset of the boot code that the IPL3 loads. */
constexpr std::size_t kBootRomOffset = 0x1000;
/** Cartridge offset of the word that records where the LZHUF stream of the overlay starts. */
constexpr std::size_t kOverlayStreamPointer = 0x1498;

/**
 * Require the original 8 MiB big-endian USA cartridge, game code NEGE.
 *
 * @param rom Cartridge image.
 * @return Nothing, or an `ErrorCode::InvalidInput` error.
 */
std::expected<void, Error> checkOriginalCartridge(std::span<const std::uint8_t> rom);

/**
 * Find where the assets of the original cartridge start, after its LZHUF overlay stream.
 *
 * @param rom Original cartridge image.
 * @return Cartridge offset of the first asset.
 */
std::size_t originalAssetsOffset(const std::vector<std::uint8_t> &rom);

/**
 * Write the CIC-6102 checksum of the first megabyte after the boot code into the header.
 *
 * @param rom Cartridge image to change.
 */
void writeCic6102Checksum(std::vector<std::uint8_t> &rom);

} // namespace Tools::Common
