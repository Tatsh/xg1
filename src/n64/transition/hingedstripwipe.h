#ifndef XG1_N64_HINGEDSTRIPWIPE_H
#define XG1_N64_HINGEDSTRIPWIPE_H

/**
 * @file
 * Screen wipe of vertical strips that unfold about alternating hinges, and its parameters.
 */

#include "n64/frontend/menuquad.h"
#include "n64/libultra/include/gu.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertiles.h"

/** Strip geometry and channel limits used by the alternating hinge transition. */
enum {
    HINGE_WIPE_STRIP_COUNT = 10, /*!< Number of strips, matrices, queued quads, and flushes. */
    HINGE_WIPE_STRIP_WIDTH = 32, /*!< Horizontal strip extent, in vertex coordinate units. */
    HINGE_WIPE_HEIGHT = 240,     /*!< Vertical extent before hinge rotation. */
    HINGE_WIPE_REVERSED_LOCAL_Y = -241, /*!< Local Y origin for even strips. */
    HINGE_WIPE_STAGGER_RANGE = 256,     /*!< Integer stagger numerator before division by ten. */
    HINGE_WIPE_COLOR_MAX = 255          /*!< Maximum nominal input and clamped output channel. */
};

/** Progress multiplier before strip staggering, evaluated in single precision. */
#define HINGE_WIPE_PROGRESS_SCALE 2.0f
/** Initial phase delay before a strip begins to unfold. */
#define HINGE_WIPE_PHASE_DELAY 256.0f
/** Fully unfolded phase and full interpolated alpha. */
#define HINGE_WIPE_PHASE_FULL 255.0f
/** Single-precision reciprocal used separately on both colour-interpolation terms. */
#define HINGE_WIPE_COLOR_RECIPROCAL (1.0f / 255.0f)
/** Roll change per unit of remaining phase, evaluated as double before float narrowing. */
#define HINGE_WIPE_DEGREES_PER_PHASE 0.46875
/** Unit scale supplied to the fixed-point position matrix builder. */
#define HINGE_WIPE_MATRIX_SCALE 1.0f
/**
 * Lesser value using the original <= comparison; arguments may be evaluated repeatedly.
 *
 * @param a The first value.
 * @param b The second value, selected when the values are equal.
 */
#define HINGE_WIPE_MIN(a, b) ((a) <= (b) ? (a) : (b))
/**
 * Greater value using the original <= comparison; arguments may be evaluated repeatedly.
 *
 * @param a The first value.
 * @param b The second value, selected when the values are equal.
 */
#define HINGE_WIPE_MAX(a, b) ((a) <= (b) ? (b) : (a))
/**
 * Clamp a truncated channel to 0..255; the expression may be evaluated repeatedly.
 *
 * @param value The channel, truncated to s32 before clamping.
 */
#define HINGE_WIPE_COLOR(value)                                                                    \
    HINGE_WIPE_MAX(HINGE_WIPE_MIN((s32)(value), HINGE_WIPE_COLOR_MAX), 0)
/**
 * Raw phase for a stagger index 0..9; arguments may be evaluated repeatedly by clamping.
 *
 * @param progress The transition progress, scaled by HINGE_WIPE_PROGRESS_SCALE.
 * @param index The stagger index, from zero through nine.
 */
#define HINGE_WIPE_PHASE(progress, index)                                                          \
    ((progress) * HINGE_WIPE_PROGRESS_SCALE +                                                      \
     ((index) * HINGE_WIPE_STAGGER_RANGE / HINGE_WIPE_STRIP_COUNT) - HINGE_WIPE_PHASE_DELAY)

/**
 * Draw ten vertical strips with alternating hinges and staggered phase and edge colours.
 * Phase clamps twice progress plus an integer stagger minus 256 to 0..255. Odd strips use
 * their own index for the stagger; even strips use nine minus their index. Remaining phase
 * times 0.46875 determines roll. Odd strips rotate positively about Y zero; even strips
 * rotate negatively about Y 240 and swap edge colours. Local even-strip Y is -241.
 * One edge uses input RGB with alpha 255. The opposite edge interpolates RGB towards the
 * inverse input as phase decreases, clamps truncated channels, and uses truncated phase alpha.
 * Every strip allocates a matrix and queues and flushes a quad, including fully folded strips.
 * Shared perspective projection and normalisation are loaded before the strip loop.
 * @param progress Transition progress, normally 0..255; signed values permit endpoint overshoot.
 * @param red Nominal red channel, 0..255, packed into the low byte of vertex colours.
 * @param green Nominal green channel, 0..255, packed into bits 8..15.
 * @param blue Nominal blue channel, 0..255, packed into bits 16..23.
 * @pre Graphics and menu batching are initialised. Frame storage has ten free matrices and
 * forty free vertices. Command storage accommodates the setup, matrices, and ten batch flushes.
 * Existing queued geometry has sufficient additional storage for its first flush.
 * @ghidraAddress USA: 0x80060218
 */
void DrawAlternatingHingedStripWipe(s32 progress, s32 red, s32 green, s32 blue);

#endif
