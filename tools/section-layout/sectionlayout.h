#pragma once

/**
 * @file
 * Section padding and alignment changes of compiled objects.
 */

#include <cstdint>
#include <expected>
#include <map>
#include <string>
#include <vector>

#include "error.h"

/** Give compiled objects the section layout of the original link. */
namespace Tools::SectionLayout {

/** Changes to make to an object's sections. */
struct Layout {
    /**
     * Remove the size padding that these assemblers add to sections. The original assemblers did
     * not pad, and the gaps of the original link come from section alignment alone. A code
     * section ends at its last sized symbol or IDO procedure and declares 4-byte alignment. Data
     * sections declare at most 8-byte alignment, that of a double. An initialised data section ends
     * after its last symbol, relocated word, and nonzero byte, rounded up to its alignment.
     * Uninitialised sections keep their size.
     */
    bool trim = false;
    /** Lowered declared alignment of named sections, in bytes. */
    std::map<std::string, std::uint32_t> alignments;
};

/**
 * Apply a layout to an object.
 *
 * Only zero padding is removed. A code section without sized symbols keeps its size. Section bytes,
 * relocations, and symbols are otherwise unchanged.
 *
 * @param object Object file contents.
 * @param layout Changes to make.
 * @return The changed object, or an error when the object is invalid or data follows the last
 *     symbol of a section.
 */
std::expected<std::vector<std::uint8_t>, Common::Error> apply(std::vector<std::uint8_t> object,
                                                              const Layout &layout);

} // namespace Tools::SectionLayout
