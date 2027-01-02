#ifndef XG1_N64_TRACKRECORDPREVIEW_H
#define XG1_N64_TRACKRECORDPREVIEW_H

/**
 * @file
 * Preview of the three best records of the highlighted track on the track selection screen.
 */

#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"

/** Geometry, text, and animation constants for the three-record preview. */
enum {
    TRACK_PREVIEW_GROUP_SIZE = 3,        /*!< Tracks per preview layout group. */
    TRACK_PREVIEW_FIRST_Y = 61,          /*!< First layout's record baseline. */
    TRACK_PREVIEW_SECOND_Y = 80,         /*!< Second layout's record baseline. */
    TRACK_PREVIEW_THIRD_Y = 99,          /*!< Third layout's record baseline. */
    TRACK_PREVIEW_FIRST_TIP_Y = 60,      /*!< First layout's triangle tip Y coordinate. */
    TRACK_PREVIEW_SECOND_TIP_Y = 120,    /*!< Second layout's triangle tip Y coordinate. */
    TRACK_PREVIEW_THIRD_TIP_Y = 180,     /*!< Third layout's triangle tip Y coordinate. */
    TRACK_PREVIEW_LEFT = 64,             /*!< Black edge X coordinate. */
    TRACK_PREVIEW_RIGHT = 196,           /*!< White tip X coordinate. */
    TRACK_PREVIEW_TOP_OFFSET = -4,       /*!< Black edge top relative to the baseline. */
    TRACK_PREVIEW_BOTTOM_OFFSET = 60,    /*!< Black edge bottom relative to the baseline. */
    TRACK_PREVIEW_VERTEX_COUNT = 3,      /*!< Triangle vertices allocated from the menu frame. */
    TRACK_PREVIEW_OPACITY_ONE = 65536,   /*!< Full animation opacity in fixed point. */
    TRACK_PREVIEW_ALPHA_DIVISOR = 512,   /*!< Divisor for triangle and title opacity. */
    TRACK_PREVIEW_COLOR_MAX = 255,       /*!< White vertex colour component. */
    TRACK_PREVIEW_TEXT_RGB = 0xffffff,   /*!< White title text colour. */
    TRACK_PREVIEW_TITLE_HEIGHT = 16,     /*!< Title font pixel height. */
    TRACK_PREVIEW_POINTS_MODE = 2,       /*!< Race mode selecting score rather than lap records. */
    TRACK_PREVIEW_RANK_DELAY = 8,        /*!< Horizontal animation stagger per rank. */
    TRACK_PREVIEW_VALUE_X = 38,          /*!< Record value's horizontal origin. */
    TRACK_PREVIEW_NAME_OFFSET = 62,      /*!< Name origin relative to the record value. */
    TRACK_PREVIEW_ROW_UNITS = 7,         /*!< Record row separation in layout units. */
    TRACK_PREVIEW_ROW_UNIT_HEIGHT = 4,   /*!< Pixels per record row layout unit. */
    TRACK_PREVIEW_VALUE_WIDTH = 44,      /*!< Numeric score region width. */
    TRACK_PREVIEW_TIME_WIDTH = 50,       /*!< Formatted lap-time region width. */
    TRACK_PREVIEW_VALUE_LAYOUT = 4,      /*!< Text layout flags for values. */
    TRACK_PREVIEW_NAME_LAYOUT = 2,       /*!< Text layout flags for names. */
    TRACK_PREVIEW_TEXT_SCALE = 1,        /*!< Formatter region/scale argument. */
    TRACK_PREVIEW_TICKS_PER_SECOND = 60, /*!< Record time ticks per second. */
    TRACK_PREVIEW_SECONDS_PER_MINUTE = 60, /*!< Seconds per displayed minute. */
    TRACK_PREVIEW_HUNDREDTHS = 100,        /*!< Displayed subdivisions of a second. */
    TRACK_PREVIEW_TIME_BUFFER = 64         /*!< Temporary wide time buffer capacity. */
};

/** Convert inverse opacity to the intermediate cubic animation fraction. */
#define TRACK_PREVIEW_FRACTION_SCALE (1.0 / 256.0)
/** Convert the cubic fraction to horizontal pixel displacement. */
#define TRACK_PREVIEW_CUBIC_SCALE (1.0 / 65536.0)
/**
 * Smaller value using the original <= comparison; arguments may be evaluated twice.
 *
 * @param a The first value.
 * @param b The second value.
 */
#define TRACK_PREVIEW_MIN(a, b) ((a) <= (b) ? (a) : (b))

/** Title format selecting shadows, pixel height, colour, and opacity.
 * @ghidraAddress USA: 0x8009e270
 */
extern const char g_szTrackPreviewTitleFormat[5];
/** Score formatter controls for layout, region, and signed decimal output.
 * @ghidraAddress USA: 0x8009e278
 */
extern const char g_szTrackPreviewScoreFormat[4];
/** Name formatter controls for layout, region, and byte-string output.
 * @ghidraAddress USA: 0x8009e27c
 */
extern const char g_szTrackPreviewNameFormat[4];
/** Decimal minutes followed by two-digit arithmetic seconds and hundredths.
 * @ghidraAddress USA: 0x8009e280
 */
extern const char g_szTrackPreviewTimeFormat[9];
/** Lap-time formatter controls for layout, region, and wide-string output.
 * @ghidraAddress USA: 0x8009e28c
 */
extern const char g_szTrackPreviewWideTimeFormat[4];

/**
 * Draw a gradient triangle and three score or lap-time records for a selected track.
 * Track index modulo three selects the triangle and row layout. The opacity argument supplies
 * triangle alpha through signed division by 512 and byte narrowing; the title receives the
 * same signed quotient. Mode two selects score records. Other modes display signed lap ticks
 * as decimal minutes, two-digit seconds, and truncated two-digit hundredths. A zero stationary
 * argument applies a rank-staggered cubic horizontal entrance, capped at zero from above.
 * @param trackIndex Valid index in the live track-record table.
 * @param opacity Fixed-point opacity, normally 0..65536.
 * @param stationary Nonzero to suppress horizontal entrance displacement.
 * @pre Menu graphics storage has three available vertices and six available commands before
 * font rendering. Record names are terminated byte strings. The font subsystem is initialised.
 * Signed opacity subtraction, animation conversion, and vertex coordinates remain representable.
 * @ghidraAddress USA: 0x800dfe94
 */
void DrawTrackHighScorePreview(s32 trackIndex, s32 opacity, s32 stationary);

#endif
