#ifndef XG1_N64_RESULTNOTIFICATION_H
#define XG1_N64_RESULTNOTIFICATION_H

/**
 * @file
 * Rendering of the unlock notification presentation, with its layout constants, fade
 * helpers, and strings.
 */

#include "common/sceneanimation.h"
#include "n64/resource/resource.h"
#include "n64/results/presentation.h"
#include "n64/results/resultsinit.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/styledtext.h"

/** Notification text dimensions, frame thresholds, and rendering parameters. */
enum {
    RESULT_NOTIFICATION_LINE_COUNT = 2,  /*!< Maximum number of parsed message lines. */
    RESULT_NOTIFICATION_LINE_UNITS = 48, /*!< 16-bit code units per line, including termination. */
    RESULT_NOTIFICATION_SCREEN_WIDTH = 320, /*!< Horizontal centring width in pixels. */
    RESULT_NOTIFICATION_HEADING_FRAME = 75, /*!< Frame at the centre of the heading fade. */
    RESULT_NOTIFICATION_HEADING_PEAK = 512, /*!< Unclamped opacity at the centre frame. */
    RESULT_NOTIFICATION_FADE_STEP = 16,     /*!< Heading and character opacity change per frame. */
    RESULT_NOTIFICATION_OPACITY_MAX = 255,  /*!< Fully opaque text. */
    RESULT_NOTIFICATION_HEADING_TEXT = 202, /*!< Localised heading text identifier. */
    RESULT_NOTIFICATION_FONT_HEIGHT = 16,   /*!< Font pixel height configured before each pass. */
    RESULT_NOTIFICATION_HEADING_Y = 120,    /*!< Heading text-region vertical origin. */
    RESULT_NOTIFICATION_CENTER_LAYOUT = FONT_ALIGN_CENTER, /*!< Centred heading alignment flags. */
    RESULT_NOTIFICATION_LEFT_LAYOUT = FONT_ALIGN_LEFT, /*!< Left-aligned character layout flags. */
    RESULT_NOTIFICATION_LINE_Y = 96,        /*!< First message text-region Y origin in pixels. */
    RESULT_NOTIFICATION_LINE_STEP = 22,     /*!< Vertical advance between the two message lines. */
    RESULT_NOTIFICATION_REVEAL_DELAY = 320, /*!< Frames before the first character fade begins. */
    RESULT_NOTIFICATION_TEXT_WHITE = 0xffffff, /*!< Text RGB colour before opacity assignment. */
    RESULT_NOTIFICATION_TEXTURE_SCALE = 65535  /*!< Full texture scale in the restored RSP state. */
};

/** Greater operand; arguments may be evaluated more than once.
 * @param a First numeric operand.
 * @param b Second numeric operand.
 * @return The greater operand, or b when equal.
 */
#define RESULT_NOTIFICATION_MAX(a, b) ((a) > (b) ? (a) : (b))
/** Lesser operand; arguments may be evaluated more than once.
 * @param a First numeric operand.
 * @param b Second numeric operand.
 * @return The lesser operand, or a when equal.
 */
#define RESULT_NOTIFICATION_MIN(a, b) ((a) > (b) ? (b) : (a))
/** Nonnegative magnitude; the argument may be evaluated more than once.
 * @param value Signed value representable when negated.
 * @return The magnitude of value.
 */
#define RESULT_NOTIFICATION_ABS(value) ((value) >= 0 ? (value) : -(value))
/** Heading opacity before clamping; the state frame is read at each evaluation.
 * @param state Readable animation prefix with representable signed frame arithmetic.
 * @return Unclamped heading opacity, possibly negative.
 */
#define RESULT_NOTIFICATION_HEADING_OPACITY(state)                                                 \
    (RESULT_NOTIFICATION_HEADING_PEAK -                                                            \
     RESULT_NOTIFICATION_ABS((s32)(state)->frame - RESULT_NOTIFICATION_HEADING_FRAME) *            \
         RESULT_NOTIFICATION_FADE_STEP)

/** Nonzero after playback loops to frame 300; every message character then renders at full opacity.
 * @ghidraAddress USA: 0x8017abdc
 */
extern s32 g_nResultNotificationTextFullyVisible;
/** Shadow, layout, font-height, RGB, opacity, region, and wide-text commands.
 * @ghidraAddress USA: 0x8009e8c0
 */
extern const char g_szResultNotificationHeadingFormat[8];
/** Shadow, layout, font-height, and RGB commands before measuring the message lines.
 * @ghidraAddress USA: 0x8009e8c8
 */
extern const char g_szResultNotificationMessageStyle[5];
/** Opacity, text region, and wide-text commands for one character.
 * @ghidraAddress USA: 0x8009e8d0
 */
extern const char g_szResultNotificationCharacterFormat[4];

/** Draw the scene presentation, fading heading, and two centred message lines.
 * The heading opacity is clamp(512-abs(frame-75)*16,0,255). Message characters fade in at
 * clamp((frame-characterIndex)*16-5120,0,255), with one continuous index across both lines.
 * CR and LF delimit lines; runs of either separator are skipped together. Width and current
 * character spacing advance X even for invisible characters. Shared font state and the scene
 * render-frame counter are updated, including when the unlock-text identifier is zero.
 * @pre Presentation handles, animation slots, font resources, and graphics storage are valid.
 * Each of the first two message lines has at most 47 nonseparator 16-bit code units. Frame
 * differences and opacity products are representable as signed 32-bit integers.
 * @ghidraAddress USA: 0x800ee7fc
 */
void RenderResultNotificationPresentation(void);

#endif
