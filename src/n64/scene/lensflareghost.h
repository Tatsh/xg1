#ifndef XG1_N64_LENSFLAREGHOST_H
#define XG1_N64_LENSFLAREGHOST_H

/**
 * @file
 * Constants and the screen-space renderer of lens flare ghost sprites.
 */

#include "ultratypes.h"

/** Ghost culling, texture precision, and opacity limits. */
enum {
    LENS_GHOST_CULL_MARGIN = 24,    /*!< Viewport margin in screen pixels. */
    LENS_GHOST_COLOR_MAX = 255,     /*!< White primitive colour component. */
    LENS_GHOST_TEXTURE_SHIFT = 3,   /*!< Convert quarter-pixel clipping to texture coordinates. */
    LENS_GHOST_TEXTURE_STEP = 1024, /*!< Unit texture-coordinate step in RDP fixed point. */
    LENS_GHOST_COMMAND_COORD_BITS = 12, /*!< Packed screen-coordinate field width. */
    LENS_GHOST_TEXTURE_COORD_BITS = 16  /*!< Packed texture-coordinate field width. */
};

/** Mask for an RDP screen-coordinate field. */
#define LENS_GHOST_COMMAND_COORD_MASK ((1U << LENS_GHOST_COMMAND_COORD_BITS) - 1)
/** Mask for an RDP texture-coordinate field. */
#define LENS_GHOST_TEXTURE_COORD_MASK ((1U << LENS_GHOST_TEXTURE_COORD_BITS) - 1)

/**
 * Absolute value evaluated once by the target compiler.
 * @param value Single-precision operand.
 */
#define LENS_GHOST_ABS(value) __builtin_fabsf(value)
/**
 * Smaller value using the original <= comparison; arguments may be evaluated twice.
 * @param a First operand, returned on equality.
 * @param b Second operand.
 */
#define LENS_GHOST_MIN(a, b) ((a) <= (b) ? (a) : (b))
/**
 * Larger value using the original >= comparison; arguments may be evaluated twice.
 * @param a First operand, returned on equality.
 * @param b Second operand.
 */
#define LENS_GHOST_MAX(a, b) ((a) >= (b) ? (a) : (b))
/** Contribution of the smaller absolute axis to approximate radial distance. */
#define LENS_GHOST_SECOND_AXIS_WEIGHT 0.5f
/** Opacity loss per unit of approximate projected radial distance. */
#define LENS_GHOST_RADIAL_FALLOFF 80.0f
/** Opacity envelope at the projected origin, before incoming opacity scaling. */
#define LENS_GHOST_RADIAL_MAXIMUM 96.0f
/** Scale applied after multiplying the radial envelope by incoming opacity. */
#define LENS_GHOST_OPACITY_SCALE (1.0f / 256.0f)
/** Screen-coordinate conversion to quarter pixels. */
#define LENS_GHOST_SCREEN_SCALE 4.0f
/**
 * Approximate distance from two magnitudes, with full weight on the larger axis.
 * @param x Non-negative horizontal magnitude.
 * @param y Non-negative vertical magnitude.
 */
#define LENS_GHOST_RADIAL_DISTANCE(x, y)                                                           \
    ((x) > (y) ? (x) + (y) * LENS_GHOST_SECOND_AXIS_WEIGHT :                                       \
                 (y) + (x) * LENS_GHOST_SECOND_AXIS_WEIGHT)

/**
 * Draw one white CI4 lens-flare ghost with radial opacity and origin clipping.
 * Displacement is projected XY minus projected XY times axisPosition. The viewport scales
 * displacement into screen coordinates, reversing its Y sign. Centres outside the viewport
 * plus a fixed 24-pixel margin return without commands. The radial envelope is
 * 96 minus 80 times an approximate distance; negative or unordered envelopes produce zero
 * opacity but still draw. Remaining opacity is truncated after multiplication by the input
 * opacity and 1/256. Its low byte becomes primitive alpha. Texture loading clamps both axes.
 * Rectangle coordinates truncate to signed 16-bit quarter pixels, then clamp below zero.
 * The upper Y edge and T crop use half the texture width; the lower Y edge uses half its
 * height. S/T crop corrections apply at screen origin zero, independently of viewport origin.
 * @param axisPosition Finite ghost position along the projected flare axis.
 * @param pixels CI4 texels consumed by the emitted texture-load commands.
 * @param projectedX Horizontal projected source displacement.
 * @param projectedY Vertical projected source displacement.
 * @param opacity Signed incoming opacity, normally nonnegative.
 * @param width Positive texture width in texels; original callers use 16 or 32.
 * @param height Positive texture height in texels.
 * @param viewIndex Valid index in the 32-byte viewport rectangle table.
 * @pre The display-list buffer has room for twelve commands, and texture/palette state is
 * initialised. Width times height and viewport bounds fit signed 32 bits. Floating-point
 * coordinates and opacity permit finite signed conversions. The palette is loaded by the
 * caller; the texture pointer is retained in commands and must remain valid for rendering.
 * @ghidraAddress USA: 0x800ff45c
 */
void RenderLensFlareGhostSprite(f32 axisPosition,
                                const u8 *pixels,
                                f32 projectedX,
                                f32 projectedY,
                                s32 opacity,
                                s32 width,
                                s32 height,
                                s32 viewIndex);

#endif
