#ifndef XG1_RESULTSCELL_DRAFT_H
#define XG1_RESULTSCELL_DRAFT_H

#include "postraceresults.h"

enum {
    RESULTS_CELL_HIDDEN = -1,
    RESULTS_CELL_OPAQUE = 255,
    RESULTS_CELL_HALF_TURN = 180,
    RESULTS_CELL_FULL_TURN = 360,
    RESULTS_CELL_GRADIENT_OFFSET = 64,
    RESULTS_CELL_REVEAL_COLUMN_STEP = 2,
    RESULTS_CELL_REVEAL_TICKS = 60,
    RESULTS_CELL_REVEAL_DIVISOR = 8,
    RESULTS_CELL_REVEAL_OPACITY_STEP = 16,
    RESULTS_CELL_TEXT_BASELINE = 2,
    RESULTS_CELL_BASELINE_NUMERATOR = 5,
    RESULTS_CELL_BASELINE_DIVISOR = 8,
    RESULTS_CELL_FONT_HEIGHT = 16,
    RESULTS_CELL_TEXT_REGION_HEIGHT = 1,
    RESULTS_CELL_SUBPIXELS = 4,
    RESULTS_CELL_SPRITE_SCALE = 0xc000
};

#define RESULTS_CELL_SCALE_ONE 1.0f
#define RESULTS_CELL_ZOOM_OPACITY_SCALE (1.0 / 256.0)
#define RESULTS_CELL_ZOOM_BASE 1.0
#define RESULTS_CELL_GRADIENT_TOP_RIGHT 80.0f
#define RESULTS_CELL_GRADIENT_TOP_LEFT 160.0
#define RESULTS_CELL_GRADIENT_BOTTOM_RIGHT 32.0f
#define RESULTS_CELL_GRADIENT_BOTTOM_LEFT 64.0
#define RESULTS_CELL_SCALE_EPSILON 0.001
#define RESULTS_CELL_WHITE_RGB 0x00ffffffU
#define RESULTS_CELL_GRAY_RGB(value) ((u32)(value) | ((u32)(value) << 8) | ((u32)(value) << 16))

/** @ghidraAddress USA: 0x8017aba4 */
extern s32 g_nResultsCellX;
/** @ghidraAddress USA: 0x8017aba8 */
extern s32 g_nResultsCellY;
/** @ghidraAddress USA: 0x8017abac */
extern s32 g_nResultsCellIndex;
/** @ghidraAddress USA: 0x8017abb0 */
extern s32 g_nResultsFirstRevealColumn;
/** @ghidraAddress USA: 0x8017abb4 */
extern s32 g_nResultsLastRevealColumn;
/** @ghidraAddress USA: 0x8017abb8 */
extern s32 g_nResultsFlipStartColumn;
/** @ghidraAddress USA: 0x8017abbc */
extern s32 g_nResultsRowFlipAngle;
/** @ghidraAddress USA: 0x8017abc0 */
extern s32 g_nResultsRowRevealTick;
/** @ghidraAddress USA: 0x8017abc4 */
extern s32 g_nResultsRowOpacity;
/** @ghidraAddress USA: 0x8017abc8 */
extern s32 g_nResultsRowSlideOffsetX;
/** @ghidraAddress USA: 0x8017abcc */
extern u32 g_dwResultsRowTextColor;
/** @ghidraAddress USA: 0x8017abd4 */
extern Mtx *g_pResultsRowFlipMatrix;

#endif
