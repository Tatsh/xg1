#ifndef XG1_N64_FONTLOOKUP_H
#define XG1_N64_FONTLOOKUP_H

/**
 * @file
 * Glyph lookup in the loaded font database and its character fallback table.
 */

#include "n64/text/font.h"

/** Lookup cost and verified fallback-table dimensions. */
enum {
    FONT_LOOKUP_FALLBACK_COUNT = 59,  /*!< Records in the USA composite-character table. */
    FONT_LOOKUP_FAMILY_PENALTY = 256, /*!< Cost added for a different font family. */
    FONT_LOOKUP_UPSCALE_PENALTY = 2,  /*!< Multiplier for native heights below the request. */
    FONT_LOOKUP_SCALE_SHIFT = 16      /*!< Fractional bits in the returned glyph scale. */
};

/** Fallback character decomposition; a zero companion resolves to no second glyph. */
typedef struct {
    u16 character; /*!< Character code replaced by this record. */
    u16 primary;   /*!< Character resolved recursively for the primary glyph. */
    u16 companion; /*!< Character resolved first when companion output is requested. */
} FontCharacterFallback;

/** Relocated database, required even when its range count is zero.
 * @ghidraAddress USA: 0x8015c8d0
 */
extern FontDatabase *g_pFontDatabase;

/** USA fallback decompositions, consulted only when no database range matches.
 * @ghidraAddress USA: 0x80096420
 */
extern const FontCharacterFallback g_adFontCharacterFallbacks[FONT_LOOKUP_FALLBACK_COUNT];

/** Resolve a glyph and its scale with cached range/strike selection and fallbacks.
 * Prefer a matching cached interval and strike. Otherwise use the first matching
 * database interval and select its lowest-cost strike, with first-strike tie priority.
 * Cost is the height difference, doubled for upscaling, plus a family mismatch penalty.
 * Publish the selected interval and strike before calculating scale. Successful direct
 * lookup clears a supplied companion output. Fallback lookup resolves the companion
 * first when requested, then the primary; its final scale is the primary scale.
 * Space and unresolved characters return null and clear scale without changing companion.
 * @param character Unsigned 16-bit character code.
 * @param scaleFixed16 Nonnull writable output for the signed division result as 16.16 bits.
 * @param companion Optional writable output for a fallback's second glyph.
 * @return Relocated glyph descriptor, or null for space or an unresolved character.
 * @pre Database and selected strike arrays are valid and relocated. Every matching
 * interval has at least one strike and sufficient glyphs, with positive native heights.
 * Current height and family are in zero through 255. Outputs do not overlap database,
 * caches, fallback table, or each other. Fallback recursion terminates.
 * @ghidraAddress USA: 0x80061d04
 */
FontGlyphCandidate *
LookupFontGlyph(u16 character, s32 *scaleFixed16, FontGlyphCandidate **companion);

#endif
