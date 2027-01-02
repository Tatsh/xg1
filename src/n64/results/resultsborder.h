#ifndef XG1_N64_RESULTSBORDER_H
#define XG1_N64_RESULTSBORDER_H

/**
 * @file
 * The single-pixel border of the results panel and the panel geometry it reads.
 */

#include "n64/frontend/menuquad.h"
#include "n64/runtime/graphicsmemory.h"

/** Numerator of the border-opacity increase per presentation tick. */
#define RESULTS_BORDER_FADE_NUMERATOR 3U
/** Divisor of the border-opacity increase, with signed truncation towards zero. */
#define RESULTS_BORDER_FADE_DENOMINATOR 2
/** Largest border opacity, before packing into the high colour byte. */
#define RESULTS_BORDER_OPAQUE 255
/** White RGB components for the top and left border strips. */
#define RESULTS_BORDER_WHITE_RGB 0x00ffffffU
/** Position of opacity in the packed menu-vertex colour word. */
#define RESULTS_BORDER_OPACITY_SHIFT 24
/** Width of each border strip, in whole pixels. */
#define RESULTS_BORDER_THICKNESS 1

/** Panel width in whole pixels, narrowed to signed sixteen bits for border vertices.
 * @ghidraAddress USA: 0x8017ab94
 */
extern s32 g_nPostRaceResultsWidth;
/** Panel height in whole pixels, narrowed to signed sixteen bits for border vertices.
 * @ghidraAddress USA: 0x8017ab98
 */
extern s32 g_nPostRaceResultsHeight;

/** Signed results-presentation tick used to derive row reveal and border opacity.
 * @ghidraAddress USA: 0x8017aad8
 */
extern s32 g_nPostRaceResultsTick;
/** Panel left edge in whole screen pixels. @ghidraAddress USA: 0x8017ab8c */
extern s32 g_nPostRaceResultsX;
/** Panel top edge in whole screen pixels. @ghidraAddress USA: 0x8017ab90 */
extern s32 g_nPostRaceResultsY;

/**
 * Queue and flush the results panel's four single-pixel border strips.
 * Emit pipe synchronisation, translucent surface rendering with a no-op second blender,
 * shade-only colour combining, and back-face culling. Queue white left and top strips,
 * followed by black right and bottom strips. Opacity is wrapped tick times three divided
 * by two towards zero, capped only above at 255, then packed into the high colour byte.
 * Geometry is reread between calls and narrowed to signed sixteen bits. Left/top begin
 * one pixel before panel bounds; left height and bottom width include one extra pixel.
 * Cached opacity is unaffected by helper changes to the shared tick.
 * No render state is restored.
 * @pre Panel geometry, graphics cursor, menu frame, and quad-batch state are initialised.
 * Command and vertex storage have room for four border quads and any existing batch.
 * Helpers preserve valid storage. Calls are serialised with other menu drawing.
 * @ghidraAddress USA: 0x800eaa80
 */
void DrawResultsPanelBorder(void);

#endif
