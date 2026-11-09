#ifndef XG1_N64_DRAFTS_PROCEDURALTEXTURE_H
#define XG1_N64_DRAFTS_PROCEDURALTEXTURE_H

#include "n64/menubackground.h"
#include "n64/raceviewport.h"
#include "n64/resource.h"

/** Plasma fixed-point lookup, output conversion, and spatial phase increments. */
enum {
    MENU_PLASMA_PHASE_SCALE_SHIFT = 8, /*!< Logical narrowing after the wrapping phase product. */
    MENU_PLASMA_TABLE_SHIFT = 6,       /*!< Phase bits discarded before the halfword table index. */
    MENU_PLASMA_TABLE_MASK = 1023,     /*!< Wrap the lookup to 1024 signed wave samples. */
    MENU_PLASMA_COLOR_DIVISOR = 256,   /*!< Signed sum division, truncating towards zero. */
    MENU_PLASMA_COLOR_BIAS = 128, /*!< Subtracted before narrowing the palette index to a byte. */
    MENU_PLASMA_COLUMN_STEP_FIRST = 1100,  /*!< First column wave increment per output texel. */
    MENU_PLASMA_COLUMN_STEP_SECOND = 2300, /*!< Second column wave increment per output texel. */
    MENU_PLASMA_COLUMN_STEP_THIRD = 5200,  /*!< Third column wave increment per output texel. */
    MENU_PLASMA_ROW_STEP_FIRST = 1200,     /*!< First row wave increment per output row. */
    MENU_PLASMA_ROW_STEP_SECOND = 2800,    /*!< Second row wave increment per output row. */
    MENU_PLASMA_ROW_STEP_THIRD = 4100      /*!< Third row wave increment per output row. */
};

/** Signed wave samples loaded from permanent resource seventeen during frontend initialisation.
 * At least 1024 readable halfwords are required for the masked plasma lookup.
 * @ghidraAddress USA: 0x80095f60
 */
extern s16 *g_pProceduralMenuWaveTable;
/** Scale for the first full-size and scratch triangle raster calls.
 * @ghidraAddress USA: 0x8009e984
 */
extern const f32 g_flProceduralMenuFirstTriangleScale;
/** Scale for the final full-size triangle raster call.
 * @ghidraAddress USA: 0x8009e988
 */
extern const f32 g_flProceduralMenuFinalTriangleScale;

/** Rasterise one animated triangle into a palette-index image without clearing its background.
 * @param pixels Writable row-major image of width times height bytes.
 * @param width Positive image width, at most 64.
 * @param height Positive image height, at most 32, matching the fixed scan-edge workspace.
 * @param triangle Readable centre, three vertex oscillator positions, and colour phase.
 * @param scale Spatial scale applied to oscillator positions before rasterisation.
 * @pre Triangle coordinates and edge interpolation permit finite signed conversions and
 * valid scan-edge indices. Inputs do not overlap output. Untouched pixels retain prior values.
 * @ghidraAddress USA: 0x800f0ad8
 */
void RasterizeAnimatedTriangleToTexture(
    u8 *pixels, s32 width, s32 height, AnimatedTriangleState *triangle, f32 scale);

#endif
