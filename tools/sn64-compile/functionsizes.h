#pragma once

/**
 * @file
 * Function sizes of objects that the SN object converter writes.
 */

#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "error.h"

/** Compile C units with SN GCC and ASN64. */
namespace Tools::Sn64Compile {

/**
 * Restore the ELF sizes of the functions that the object converter writes without sizes.
 *
 * Without `names`, the unit must define exactly one function, at the start of `.text`, and the
 * function receives the size of the complete text. With `names`, the assembler boundaries and the
 * ELF functions must list the same procedures in the same order, aligned on four bytes, and the
 * procedures receive sizes that partition the text.
 *
 * @param object Converted object.
 * @param assembly Assembly that ASN64 read.
 * @param names Ordered procedures of a named compilation unit.
 * @return The object with sized functions, or an `ErrorCode::InvalidInput` error.
 */
std::expected<std::vector<std::uint8_t>, Common::Error>
restoreFunctionSizes(std::vector<std::uint8_t> object,
                     std::string_view assembly,
                     const std::optional<std::vector<std::string>> &names);

} // namespace Tools::Sn64Compile
