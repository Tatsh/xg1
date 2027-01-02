#ifndef XG1_TEXTENTRYWIDGET_H
#define XG1_TEXTENTRYWIDGET_H

/**
 * @file
 * Events, colours, and geometry of the text field widget of the text entry dialog.
 */

#include "n64/frontend/menuquad.h"
#include "n64/frontend/textentry.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

/** Events, font, scrolling, clipping, and caret parameters of the text field widget. */
enum {
    TEXT_FIELD_EVENT_INITIALIZE = 0,       /*!< Reset the caret blink and the scroll offsets. */
    TEXT_FIELD_EVENT_UPDATE = 2,           /*!< Advance the caret blink and ease the scroll. */
    TEXT_FIELD_EVENT_BACKGROUND = 3,       /*!< Draw the gradient field background. */
    TEXT_FIELD_EVENT_TEXT = 6,             /*!< Draw the clipped text and measure the cursor. */
    TEXT_FIELD_EVENT_CARET = 7,            /*!< Draw the caret and the side fades. */
    TEXT_FIELD_BUFFER_CAPACITY = 64,       /*!< Wide characters of the measured text copy. */
    TEXT_FIELD_FONT_FAMILY = 0,            /*!< Font family of the field text. */
    TEXT_FIELD_FONT_HEIGHT = 16,           /*!< Pixel height of the field text. */
    TEXT_FIELD_WIDTH_MARGIN = 52,          /*!< Width margin at which the text starts to scroll. */
    TEXT_FIELD_SIDE_FADE_WIDTH = 24,       /*!< Width in pixels of each side fade. */
    TEXT_FIELD_SCROLL_FRACTION_BITS = 4,   /*!< Fraction bits of the 12.4 scroll offsets. */
    TEXT_FIELD_SCROLL_SMOOTH_DIVISOR = 64, /*!< Divisor of the remaining scroll per frame. */
    TEXT_FIELD_SCROLL_PIXEL_STEP = 16,     /*!< Extra scroll per frame in 12.4 units. */
    TEXT_FIELD_SCROLL_HYSTERESIS = 32,     /*!< Pixels of cursor motion before a new target. */
    TEXT_FIELD_BORDER_SIZE = 1,            /*!< Thickness of the full-screen field border. */
    TEXT_FIELD_CLIP_LEFT_INSET = 3,        /*!< Left scissor inset from the field in pixels. */
    TEXT_FIELD_CLIP_RIGHT_INSET = 6,       /*!< Right scissor inset from the field in pixels. */
    TEXT_FIELD_SCREEN_WIDTH = 320,         /*!< Screen width restored to the scissor. */
    TEXT_FIELD_SCREEN_HEIGHT = 240,        /*!< Screen height of the scissor. */
    TEXT_FIELD_TEXT_BASELINE = 14,         /*!< Text offset below the field top in pixels. */
    TEXT_FIELD_CARET_BASELINE = 17,        /*!< Caret offset below the field top in pixels. */
    TEXT_FIELD_CARET_BORDER = 2,           /*!< Caret inset from the character edges. */
    TEXT_FIELD_CARET_HEIGHT = 2,           /*!< Caret height in pixels. */
    TEXT_FIELD_MIN_CURSOR_WIDTH = 2,       /*!< Smallest recorded width before the cursor. */
    TEXT_FIELD_EMPTY_CHARACTER_WIDTH = 8,  /*!< Caret character width past the text end. */
    TEXT_FIELD_BLINK_MASK = 15,            /*!< Mask of the 16-frame caret blink period. */
    TEXT_FIELD_BLINK_VISIBLE_FRAMES = 8    /*!< Frames of each period that show the caret. */
};

/** Field background RGB at the top edge, combined with the dialog opacity. */
#define TEXT_FIELD_GRADIENT_TOP 0x00303020U
/** Field background RGB at the bottom edge, combined with the dialog opacity. */
#define TEXT_FIELD_GRADIENT_BOTTOM 0x00605550U
/** Text colour of the full-screen layout. */
#define TEXT_FIELD_FULLSCREEN_COLOR 0x00ffffffU
/** Text colour of the windowed layout. */
#define TEXT_FIELD_WINDOW_COLOR 0xffffddbbU
/** Caret RGBA colour. */
#define TEXT_FIELD_CARET_COLOR 0xff40ffffU
/**
 * Whole-pixel text scroll of a field entry, less the side fade width.
 *
 * @param entry The text field menu entry.
 */
#define TEXT_FIELD_SCROLL_PIXELS(entry)                                                            \
    (((entry).transition.textScrollOffset >> TEXT_FIELD_SCROLL_FRACTION_BITS) -                    \
     TEXT_FIELD_SIDE_FADE_WIDTH)

/**
 * Styled text format of the field text, the codes r, z, m, c, l, and a.
 *
 * @ghidraAddress USA: 0x8009e174
 */
extern const char g_szTextEntryFieldFormat[7];

#endif
