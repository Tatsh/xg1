#ifndef XG1_N64_TEXTENTRYCHARACTER_H
#define XG1_N64_TEXTENTRYCHARACTER_H

/**
 * @file
 * Character key widget of the text-entry keyboard and its layout and colour constants.
 */

#include "n64/frontend/menuquad.h"
#include "n64/frontend/textentryupdate.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

/** Character-key callback events, layout dimensions, and input result. */
enum {
    TEXT_CHARACTER_INITIALIZE = 0,         /*!< Initialisation requires no per-key state changes. */
    TEXT_CHARACTER_RELEASE = 1,            /*!< Release requires no per-key cleanup. */
    TEXT_CHARACTER_UPDATE = 2,             /*!< Per-key updates do not change state. */
    TEXT_CHARACTER_BACKGROUND = 3,         /*!< Draw the key background in full-screen layout. */
    TEXT_CHARACTER_GLYPH = 6,              /*!< Draw the formatted key glyph. */
    TEXT_CHARACTER_REPEAT_INPUT = 9,       /*!< Process one dispatched repeated button bit. */
    TEXT_CHARACTER_X_INSET = 1,            /*!< Pixel inset for background and glyph X. */
    TEXT_CHARACTER_BACKGROUND_Y_INSET = 4, /*!< Pixel inset for the background top. */
    TEXT_CHARACTER_BASELINE_NUMERATOR = 7, /*!< Multiplier for glyph baseline placement. */
    TEXT_CHARACTER_BASELINE_DENOMINATOR = 8,  /*!< Divisor for glyph baseline placement. */
    TEXT_CHARACTER_TEXT_REGION_HEIGHT = 1,    /*!< Region height supplied to the text formatter. */
    TEXT_CHARACTER_FONT_HEIGHT = 16,          /*!< Unselected glyph pixel height. */
    TEXT_CHARACTER_SELECTED_FONT_HEIGHT = 17, /*!< Selected glyph pixel height. */
    TEXT_CHARACTER_AXIS_X_MASK = 1,           /*!< Odd key indices animate horizontally. */
    TEXT_CHARACTER_REVERSE_MASK = 2, /*!< Reverse the opening offset within each index quartet. */
    TEXT_CHARACTER_HANDLED = 3       /*!< A-button result, including a full character buffer. */
};

/** Packed background vertex colour at the top left, with alpha 64 and grey 128. */
#define TEXT_CHARACTER_BACKGROUND_TOP_LEFT 0x40808080U
/** Packed background vertex colour at the top right and bottom left, with grey 80. */
#define TEXT_CHARACTER_BACKGROUND_EDGE 0x40505050U
/** Packed background vertex colour at the bottom right, with grey 32. */
#define TEXT_CHARACTER_BACKGROUND_BOTTOM_RIGHT 0x40202020U
/** Selected glyph RGB bits; the formatter supplies opacity separately. */
#define TEXT_CHARACTER_SELECTED_COLOR 0x0000ffffU
/** Unselected glyph RGB bits; the formatter supplies opacity separately. */
#define TEXT_CHARACTER_NORMAL_COLOR 0x00c0c0c0U
/**
 * Squared, clamped opening displacement multiplier, in pixels.
 * The text-rendering path has an identical literal at 0x8009e170.
 * @ghidraAddress USA: 0x8009e160
 */
#define TEXT_CHARACTER_OPEN_DISTANCE 256.0f

/**
 * Maximum text byte length excluding the terminator, capped at 63 by the dialog opener.
 * @ghidraAddress USA: 0x8017a9a4
 */
extern u32 g_dwTextEntryMaximumLength;
/**
 * Shadowed glyph-format commands for region, height, alignment, colour, opacity, and code unit.
 * @ghidraAddress USA: 0x8009e128
 */
extern const char g_szTextEntryCharacterFormat[8];

/**
 * Draw a keyboard key or insert its low character byte into the shared text buffer.
 * Full-screen opening uses a squared displacement of clamped one minus the opening amount.
 * Odd indices move along X; even indices move along Y, with direction from the second index bit.
 * Background rendering is suppressed outside full-screen layout. Entry coordinates are not changed.
 * @param entries Readable N64 menu-entry array with the original 52-byte stride.
 * @param index Valid entry index; value.index supplies the character code.
 * @param event One of the TEXT_CHARACTER event constants; other values have no effect.
 * @param buttons One dispatched button bit; only an exact CONT_A value inserts a character.
 * @param context Unused shared menu callback context.
 * @return TEXT_CHARACTER_HANDLED for A during the input event, even if the length limit prevents
 * insertion; zero for drawing, other buttons, and unsupported events.
 * @pre The text buffer is terminated, 0 <= cursor <= length <= maximumLength <= 63, and graphics
 * storage has room for emitted commands, one background quad, and the glyph. The dialog and text
 * formatter are initialised. Coordinate calculations and height times seven fit signed 32 bits.
 * @ghidraAddress USA: 0x800dc1d8
 */
s32 HandleTextEntryCharacterKey(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
