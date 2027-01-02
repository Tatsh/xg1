#ifndef XG1_N64_RACERLABELS_H
#define XG1_N64_RACERLABELS_H

/**
 * @file
 * The name and race-position labels drawn over other racers, the point projection they use,
 * and their format strings and depth limits.
 */

#include "gbi.h"

/** Projected label modes, screen margins, and text parameters. */
enum {
    PROJECTED_LABEL_POSITION_MODE = 2,     /*!< Display race position instead of the driver name. */
    PROJECTED_LABEL_FONT_HEIGHT = 5,       /*!< Requested label font height in pixels. */
    PROJECTED_LABEL_COLOR = 0xffffff,      /*!< White RGB; formatted text forces opaque alpha. */
    PROJECTED_LABEL_MAXIMUM_OPACITY = 255, /*!< Full opacity and transparency divisor. */
    PROJECTED_LABEL_HORIZONTAL_MARGIN = 24, /*!< Extra horizontal viewport extent in pixels. */
    PROJECTED_LABEL_VERTICAL_MARGIN = 6,    /*!< Extra vertical viewport extent in pixels. */
    PROJECTED_LABEL_TEXT_REGION_SIZE = 1    /*!< Width and height of each positioned text region. */
};

/**
 * Translucent label render mode with depth comparison and no depth-buffer update.
 * @param cycle Literal 1 or 2 selecting the RDP blender cycle.
 * @return Render-mode bitmask for the requested cycle.
 */
#define PROJECTED_LABEL_RENDER_MODE(cycle)                                                         \
    (IM_RD | CVG_DST_FULL | FORCE_BL | Z_CMP | ZMODE_XLU |                                         \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/**
 * Select the smaller value, preferring the second argument for unordered comparisons.
 * Arguments may be evaluated more than once.
 * @param a First expression, without side effects.
 * @param b Second expression, without side effects.
 * @return First value if a is at most b, otherwise the second value.
 */
#define PROJECTED_LABEL_MIN(a, b) ((a) <= (b) ? (a) : (b))

/**
 * Select the larger value, preferring the first argument for unordered comparisons.
 * Arguments may be evaluated more than once.
 * @param a First expression, without side effects.
 * @param b Second expression, without side effects.
 * @return Second value if a is at most b, otherwise the first value.
 */
#define PROJECTED_LABEL_MAX(a, b) ((a) <= (b) ? (b) : (a))

/**
 * Render projected names or race positions for unfinished racers other than the camera owner.
 * Updates camera label visibility flags after frustum and viewport tests. Finished racers and
 * the camera owner preserve their flags. Final opacity combines camera fade with transparency.
 * Solo-score mode skips all drawing and state changes. Requires valid camera, viewport, racer,
 * profile, font, and graphics-command storage; the matrix bank must select a valid projection.
 * @param cameraIndex Valid camera and viewport index, normally zero through three.
 * @ghidraAddress USA: 0x8006ab30
 */
void RenderProjectedRacerLabels(s32 cameraIndex);

/**
 * Transform a point by a row-vector matrix and divide XYZ by the resulting homogeneous W.
 * The original guard compares the magnitude of W truncated to a signed integer with its
 * threshold of 0.00001. Rejected points receive the fallback coordinates (0, 0, -100).
 * @param matrix Readable 4 by 4 single-precision transformation matrix.
 * @param point Readable three-component point.
 * @param output Writable three-component result; may alias the point or matrix.
 * @ghidraAddress USA: 0x80055564
 */
void ProjectPointWithGuardedHomogeneousDivide(f32 matrix[4][4], f32 point[3], f32 output[3]);

/** Enable shadows, centre text, select height, and set white RGB. @ghidraAddress USA: 0x8004c3a0 */
extern const char g_szProjectedLabelSetupFormat[5];
/** Set alpha and a positioned region, then draw a signed rank. @ghidraAddress USA: 0x8004c3a8 */
extern const char g_szProjectedLabelPositionFormat[4];
/** Set alpha and a positioned region, then draw a byte string. @ghidraAddress USA: 0x8004c3ac */
extern const char g_szProjectedLabelNameFormat[4];
/** Height above the racer along its up vector, in world units. @ghidraAddress USA: 0x8004c3b0 */
#define PROJECTED_LABEL_HEIGHT 32.0
/** Exclusive lower projected XY limit. @ghidraAddress USA: 0x8004c3b8 */
#define PROJECTED_LABEL_CLIP_MINIMUM (-1.0f)
/** Exclusive upper projected XYZ limit and primitive-depth clamp. @ghidraAddress USA: 0x8004c3bc */
#define PROJECTED_LABEL_CLIP_MAXIMUM 1.0f
/** Shared visibility threshold when finish detection is disabled. @ghidraAddress USA: 0x8004c3c0 */
#define PROJECTED_LABEL_UNRESTRICTED_DEPTH 0.999
/** Label-in-view threshold during normal racing. @ghidraAddress USA: 0x8004c3c8 */
#define PROJECTED_LABEL_VISIBLE_DEPTH 0.99
/** Near-label threshold during normal racing. @ghidraAddress USA: 0x8004c3d0 */
#define PROJECTED_LABEL_NEAR_DEPTH 0.97
/** Convert normalised depth to the RDP primitive-depth field. @ghidraAddress USA: 0x8004c3d8 */
#define PROJECTED_LABEL_DEPTH_SCALE 32767.0f

#endif
