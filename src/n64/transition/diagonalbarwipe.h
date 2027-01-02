#ifndef XG1_N64_DIAGONALBARWIPE_H
#define XG1_N64_DIAGONALBARWIPE_H

/**
 * @file
 * Screen wipe of staggered diagonal strips that pitch into view, and its geometry and timing.
 */

#include "gu.h"
#include "n64/frontend/menuquad.h"
#include "n64/runtime/graphicsmemory.h"

/** Geometry and timing of the diagonal bar transition. */
enum {
    BAR_WIPE_STRIP_COUNT = 17,  /*!< Strips across the screen diagonal, including both ends. */
    BAR_WIPE_STAGGER_STEP = 16, /*!< Phase delay between adjacent strips. */
    BAR_WIPE_COLOR_MAX = 255,   /*!< Maximum input and interpolated colour channel. */
    BAR_WIPE_CENTER_X = 160,    /*!< Screen centre X in pixels. */
    BAR_WIPE_CENTER_Y = 120     /*!< Screen centre Y in pixels. */
};

/** Twice the input progress offsets each strip phase. */
#define BAR_WIPE_PROGRESS_SCALE 2.0f
/** Initial phase delay before the first strip becomes visible. */
#define BAR_WIPE_PHASE_DELAY 256.0f
/** Fully visible strip phase and alpha. */
#define BAR_WIPE_PHASE_FULL 255.0f
/** Single-precision reciprocal used for colour interpolation. */
#define BAR_WIPE_COLOR_RECIPROCAL (1.0f / 255.0f)
/** Squared diagonal length of the 320 by 240 pixel screen. */
#define BAR_WIPE_DIAGONAL_SQUARED 160000.0f
/** Strip width as a fraction of the screen diagonal. */
#define BAR_WIPE_STRIP_FRACTION 0.0625f
/** Fraction used to centre a quad about its local origin. */
#define BAR_WIPE_HALF_EXTENT 0.5f
/** Negative diagonal yaw in degrees. */
#define BAR_WIPE_NEGATIVE_YAW -45.0f
/** Positive diagonal yaw in degrees. */
#define BAR_WIPE_POSITIVE_YAW 45.0f
/** Pitch change in degrees per unit of remaining strip phase, evaluated as double. */
#define BAR_WIPE_DEGREES_PER_PHASE 0.3515625

/**
 * Select the lesser value; arguments may be evaluated more than once.
 *
 * @param a The first value.
 * @param b The second value, selected when the values are equal.
 */
#define BAR_WIPE_MIN(a, b) ((a) <= (b) ? (a) : (b))
/**
 * Select the greater value; arguments may be evaluated more than once.
 *
 * @param a The first value.
 * @param b The second value, selected when the values are equal.
 */
#define BAR_WIPE_MAX(a, b) ((a) <= (b) ? (b) : (a))
/**
 * Clamp a truncated colour channel; the expression may be evaluated more than once.
 *
 * @param value The channel, truncated to s32 and clamped to zero through BAR_WIPE_COLOR_MAX.
 */
#define BAR_WIPE_COLOR(value) BAR_WIPE_MAX(BAR_WIPE_MIN((s32)(value), BAR_WIPE_COLOR_MAX), 0)
/**
 * Compute the staggered phase; arguments may be evaluated more than once.
 *
 * @param progress The transition progress, scaled by BAR_WIPE_PROGRESS_SCALE.
 * @param strip The strip index, from zero through BAR_WIPE_STRIP_COUNT minus one.
 * @param reverse Nonzero gives the largest phase offset to strip zero instead of the last strip.
 */
#define BAR_WIPE_PHASE(progress, strip, reverse)                                                   \
    ((progress) * BAR_WIPE_PROGRESS_SCALE +                                                        \
     ((reverse) ? (BAR_WIPE_STRIP_COUNT - 1 - (strip)) * BAR_WIPE_STAGGER_STEP :                   \
                  (strip) * BAR_WIPE_STAGGER_STEP) -                                               \
     BAR_WIPE_PHASE_DELAY)

/**
 * Draw seventeen diagonal strips with staggered pitch, opacity, and edge colours.
 * Each visible strip allocates one frame matrix and flushes its quad immediately.
 * The second edge blends towards the inverse input colour as its phase decreases.
 * Requires valid graphics cursors, up to seventeen free frame matrices, and 68 free vertices.
 * @param progress Transition progress, normally from zero to 255.
 * @param red Red channel from zero to 255.
 * @param green Green channel from zero to 255.
 * @param blue Blue channel from zero to 255.
 * @param positiveYaw Nonzero selects positive 45-degree yaw instead of negative.
 * @param reverse Nonzero reverses the strip phase order.
 * @ghidraAddress USA: 0x8005fba8
 */
void DrawDiagonalRotatingBarWipe(
    s32 progress, s32 red, s32 green, s32 blue, s32 positiveYaw, s32 reverse);

#endif
