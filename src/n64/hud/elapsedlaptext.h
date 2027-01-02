#ifndef XG1_N64_ELAPSEDLAPTEXT_H
#define XG1_N64_ELAPSEDLAPTEXT_H

/**
 * @file
 * The lap clock of the text HUD, drawn as styled text.
 */

#include "n64/race/racerphysics.h"

/**
 * Draw the current lap clock, or the frozen final-lap clock, through styled byte text.
 * A nonzero finish-detection disable flag suppresses racer reads and drawing. An unstarted
 * lap displays zero even after finishing. Otherwise, select current tick minus lap start
 * while racing, or the stored final-lap duration after finishing. Format seven characters
 * as M:SS:hh using signed division towards zero. The minute digit is modulo ten; elapsed
 * ticks are not clamped. Hundredths truncate the 60 Hz tick remainder scaled by 100 / 60.
 * Render white, left-aligned text with shadows, font height five, and a two-by-two region.
 * The renderer's width result is discarded. Racer state is read only before the call.
 * @param racer Readable racer state; unused and may be null while drawing is suppressed.
 * @param x Horizontal reference in pixels; the region starts six pixels to its right.
 * @param y Vertical origin in pixels, forwarded unchanged to the renderer.
 * @pre Font state, command cursor, and command storage are initialised. Tick subtraction
 * and x plus six fit signed 32 bits. Negative tick values retain signed digit arithmetic
 * and may produce characters outside ASCII digits. Calls are serial with font rendering.
 * Existing incomplete racer fields remain unfinished reconstruction.
 * @ghidraAddress USA: 0x800c15cc
 */
void DrawRacerElapsedLapTimeText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
