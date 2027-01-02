#ifndef XG1_N64_BRACKETMATCH_H
#define XG1_N64_BRACKETMATCH_H

/**
 * @file
 * Drawing of one tournament bracket match box, with its layout, colour, and pulse constants.
 */

#include "common/libultra/include/math.h"
#include "n64/frontend/menuquad.h"
#include "n64/results/postraceresults.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/save/gamesavestate.h"
#include "n64/text/font.h"

/** Match-box dimensions, state opacity, and text layout parameters. */
enum {
    BRACKET_MATCH_WIDTH = 56,       /*!< Interior width and normal top-border width, in pixels. */
    BRACKET_MATCH_HEIGHT = 17,      /*!< Interior height before depth-dependent expansion. */
    BRACKET_MATCH_DEPTH_HEIGHT = 4, /*!< Additional interior height per bracket depth. */
    BRACKET_MATCH_DEPTH_Y = 2,      /*!< Upward displacement per bracket depth, in pixels. */
    BRACKET_MATCH_NORMAL_FILL_ALPHA = 64,   /*!< Interior opacity for past and future matches. */
    BRACKET_MATCH_CURRENT_FILL_ALPHA = 128, /*!< Interior opacity for the current match. */
    BRACKET_MATCH_TEXT_ALPHA = 255,         /*!< Text opacity outside the current-match pulse. */
    BRACKET_MATCH_FONT_HEIGHT = 5,          /*!< Entrant-name glyph height, in pixels. */
    BRACKET_MATCH_BORDER_WIDTH = 1, /*!< Border thickness and current-match expansion, in pixels. */
    BRACKET_MATCH_SINGLE_ENTRANT =
        1, /*!< Branch count permitting an entrant name instead of '?'. */
    BRACKET_MATCH_TEXT_Y_NUMERATOR = 7,   /*!< Numerator of the text region's vertical offset. */
    BRACKET_MATCH_TEXT_Y_DENOMINATOR = 16 /*!< Divisor of the text region's vertical offset. */
};

/** Opaque grey for an eliminated entrant in a completed match. */
#define BRACKET_MATCH_ELIMINATED_COLOR 0xff606060U
/** Opaque white for an entrant that advanced beyond a completed match. */
#define BRACKET_MATCH_ADVANCED_COLOR 0xffffffffU
/** Yellow RGB for both entrants in the current match; opacity is supplied separately. */
#define BRACKET_MATCH_CURRENT_TEXT_COLOR 0x0000ffffU
/** White RGB for entrants in future matches; opacity is supplied separately. */
#define BRACKET_MATCH_FUTURE_TEXT_COLOR 0x00ffffffU
/** Half-opacity white for the upper and left normal borders. */
#define BRACKET_MATCH_LIGHT_BORDER 0x80ffffffU
/** Half-opacity black for the lower and right normal borders. */
#define BRACKET_MATCH_DARK_BORDER 0x80000000U
/** Opaque yellow with zero blue before adding the inverse text pulse. */
#define BRACKET_MATCH_PULSE_BORDER_BASE 0xff00ffffU
/** Bright grey RGB at the interior's upper-left corner. */
#define BRACKET_MATCH_FILL_LIGHT_RGB 0x00a0a0a0U
/** Medium grey RGB at the interior's upper-right corner; the lower-right corner is black. */
#define BRACKET_MATCH_FILL_MIDDLE_RGB 0x00606060U
/** Dark grey RGB at the interior's lower-left corner. */
#define BRACKET_MATCH_FILL_DARK_RGB 0x00404040U

/**
 * Shadow, alignment, glyph height, colours, opacity, region, and two newline-separated byte
 * strings.
 * @ghidraAddress USA: 0x8009e9cc
 */
extern const char g_szBracketMatchTextFormat[11];
/**
 * Zero-terminated question mark for a branch without exactly one remaining entrant.
 * @ghidraAddress USA: 0x8009e9d8
 */
extern const char g_szBracketMatchUndecidedEntrant[2];
/**
 * Double-precision radians per menu update for the current-match pulse, equal to one sixth.
 * @ghidraAddress USA: 0x8009e9e0
 */
extern const f64 g_dBracketMatchPulseRate;
/**
 * Double-precision multiplier for the sine result, equal to 127.
 * @ghidraAddress USA: 0x8009e9e8
 */
extern const f64 g_dBracketMatchPulseAmplitude;
/**
 * Double-precision offset after sine scaling, equal to 128.
 * @ghidraAddress USA: 0x8009e9f0
 */
extern const f64 g_dBracketMatchPulseBias;

/**
 * Draw one bracket match with a grey interior, bevelled border, and two entrant labels.
 * Past matches highlight entrants whose saved points exceed match. The current match pulses text
 * opacity, tints both borders, and expands the upper and left edges by one pixel. Future labels use
 * white RGB. Geometry coordinates narrow to signed sixteen bits; the text region uses full inputs.
 * @param x Interior left edge, in pixels.
 * @param y Interior centre shifted upwards by twice depth to obtain its top edge.
 * @param match Zero-based match index compared with the live tournament stage.
 * @param depth Bracket depth; interior height is seventeen plus four times depth.
 * @param leftMatch Left subtree index from the caller; unused by this renderer.
 * @param leftCount Number of remaining left entrants; exactly one permits its saved name.
 * @param leftEntrants Entrant-index array, reread after drawing callbacks; see preconditions.
 * @param rightMatch Right subtree index from the caller; unused by this renderer.
 * @param rightCount Number of remaining right entrants; exactly one permits its saved name.
 * @param rightEntrants Entrant-index array, reread after drawing callbacks; see preconditions.
 * @pre Past matches require readable first indices on both sides regardless of counts. At text
 * rendering, each single-entrant branch requires a valid first index and zero-terminated saved
 * name. Inputs permit signed arithmetic, and graphics, quad, and font storage has sufficient
 * capacity.
 * @ghidraAddress USA: 0x800f37a0
 */
void DrawTournamentBracketMatchBox(s32 x,
                                   s32 y,
                                   s32 match,
                                   s32 depth,
                                   s32 leftMatch,
                                   s32 leftCount,
                                   s32 *leftEntrants,
                                   s32 rightMatch,
                                   s32 rightCount,
                                   s32 *rightEntrants);

#endif
