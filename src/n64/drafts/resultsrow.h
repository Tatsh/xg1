#ifndef XG1_N64_DRAFTS_RESULTSROW_H
#define XG1_N64_DRAFTS_RESULTSROW_H

#include "n64/graphicsmemory.h"

/** Signed presentation tick from which each row subtracts its reveal delay.
 * @ghidraAddress USA: 0x8017aad8
 */
extern s32 g_nPostRaceResultsTick;
/** Panel left edge in whole screen pixels. @ghidraAddress USA: 0x8017ab8c */
extern s32 g_nPostRaceResultsX;
/** Panel top edge in whole screen pixels. @ghidraAddress USA: 0x8017ab90 */
extern s32 g_nPostRaceResultsY;
/** Signed vertical spacing and cell height in whole screen pixels.
 * @ghidraAddress USA: 0x8017ab9c
 */
extern s32 g_nPostRaceResultsRowHeight;
/** Current revealed row index, assigned only after its delay expires.
 * @ghidraAddress USA: 0x8017aba0
 */
extern s32 g_nResultsRowIndex;
/** Next cell's left edge in whole pixels, initially the panel left edge.
 * @ghidraAddress USA: 0x8017aba4
 */
extern s32 g_nResultsCellX;
/** Current row's top edge in whole pixels. @ghidraAddress USA: 0x8017aba8 */
extern s32 g_nResultsCellY;
/** Next cell index, reset to zero when a revealed row begins.
 * @ghidraAddress USA: 0x8017abac
 */
extern s32 g_nResultsCellIndex;
/** Inclusive first column using the per-cell reveal animation.
 * @ghidraAddress USA: 0x8017abb0
 */
extern s32 g_nResultsFirstRevealColumn;
/** Inclusive last column using the per-cell reveal animation.
 * @ghidraAddress USA: 0x8017abb4
 */
extern s32 g_nResultsLastRevealColumn;
/** First cell whose rendering uses a nonzero row-flip transform.
 * @ghidraAddress USA: 0x8017abb8
 */
extern s32 g_nResultsFlipStartColumn;
/** Signed row-flip roll angle in degrees, copied from the indexed halfword array.
 * @ghidraAddress USA: 0x8017abbc
 */
extern s32 g_nResultsRowFlipAngle;
/** Presentation tick minus six times the row index, including nonpositive hidden rows.
 * @ghidraAddress USA: 0x8017abc0
 */
extern s32 g_nResultsRowRevealTick;
/** Row reveal tick times sixteen, capped above at 255 after signed wrapping.
 * @ghidraAddress USA: 0x8017abc4
 */
extern s32 g_nResultsRowOpacity;
/** Cubic horizontal entrance offset; odd rows negate the signed wrapped result.
 * @ghidraAddress USA: 0x8017abc8
 */
extern s32 g_nResultsRowSlideOffsetX;
/** Caller-supplied text colour, copied without masking its high byte.
 * @ghidraAddress USA: 0x8017abcc
 */
extern u32 g_dwResultsRowTextColor;
/** Packed matrix for the current nonzero row flip; zero-angle rows preserve its old pointer.
 * @ghidraAddress USA: 0x8017abd4
 */
extern Mtx *g_pResultsRowFlipMatrix;

/** Initialise reveal, cell, and flip state for one results row.
 * Always publish presentation tick minus six times row. Return zero when that value is
 * nonpositive, preserving all other row state and matrix storage. Otherwise copy column
 * selections and colour, reset the cell index, and set cell position from panel geometry.
 * Opacity is the wrapped tick times sixteen capped above at 255. Horizontal entrance uses
 * the nonnegative part of 320 minus twelve times the tick, cubes with 32-bit wrapping,
 * divides the signed result by 65536 towards zero, and negates odd-row offsets.
 * A nonzero signed flip angle allocates one menu matrix and composes translation to the row
 * centre, roll rotation, and translation back. The second centre calculation rereads shared
 * geometry after the rotation helper. Matrix pointer changes between concatenations are
 * observed. Zero-angle rows do not allocate or clear the prior flip-matrix pointer.
 * @param row Row index zero through seven for the signed angle array.
 * @param firstColumn Inclusive first column using per-cell reveal; minus one can disable it.
 * @param lastColumn Inclusive last column using per-cell reveal.
 * @param flipStartColumn First cell to which a nonzero row flip applies.
 * @param color Text colour copied unchanged, including its high byte.
 * @return One after beginning a revealed row, including zero-angle rows; zero while hidden.
 * @pre Panel globals, row angles, and menu frame storage are initialised. A nonzero angle
 * requires a nonnegative matrixCount below MENU_MATRIX_CAPACITY and working SDK matrix helpers.
 * Both row-centre translations fit the SDK fixed-point matrix format. Menu frame and shared
 * row storage are disjoint. Helpers preserve valid storage and may update shared geometry or
 * the destination pointer. Calls are serialised.
 * @ghidraAddress USA: 0x800eace0
 */
s32 BeginAnimatedResultsRow(
    s32 row, s32 firstColumn, s32 lastColumn, s32 flipStartColumn, u32 color);

#endif
