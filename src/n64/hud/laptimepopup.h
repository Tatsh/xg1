#ifndef XG1_N64_LAPTIMEPOPUP_H
#define XG1_N64_LAPTIMEPOPUP_H

/**
 * @file
 * The popup that shows a racer's completed lap time, and its styled-text command string.
 */

#include "n64/race/racerphysics.h"

/** Styled byte-text commands for centred, coloured, alpha-blended lap time with shadows.
 * Arguments are layout flags, font height, packed colour, alpha, X, Y, width, height,
 * and a byte string. The complete command string is /mzclra followed by a terminator.
 * @ghidraAddress USA: 0x8009caa8
 */
extern const char g_szLapTimePopupFormat[8];
/** Double-precision opacity units per remaining popup frame, exactly 4.25.
 * @ghidraAddress USA: 0x8009cab0
 */
extern const f64 g_dLapTimePopupFadeScale;

/** Draw the completed-lap timer while its notification counter is nonzero.
 * Begin font rendering, disable batching, and draw an eight-byte MM:SS:hh time string.
 * Convert the stored 60 Hz lap duration with signed truncating arithmetic; elapsed ticks
 * are not clamped, and the minute tens byte is not reduced modulo ten. Colours alternate
 * between yellow and white from bit two of the separate record-notification counter.
 * Opacity truncates remaining popup frames times 4.25, capped only above 255. End font
 * rendering, then decrement the current popup counter with 32-bit wrapping. Font services
 * may change racer state; values are read after setup and the counter is reloaded after end.
 * A zero entry counter suppresses every service call and write.
 * @param racer Writable racer state with valid lap and notification fields.
 * @param x Horizontal centre reference; the text region begins ten pixels to its left.
 * @param y Vertical origin of the twenty-by-twenty-pixel layout region.
 * @param fontHeight Font pixel height forwarded unchanged to styled text.
 * @pre Font state and the graphics cursor are initialised, with sufficient command storage.
 * Racer storage is disjoint from the callee's stack. The truncated opacity after setup fits
 * signed 32 bits, and x minus ten fits signed 32 bits. Negative opacity is not clamped.
 * @ghidraAddress USA: 0x800bfaf4
 */
void DrawRacerLapTimePopup(RacerPhysicsStateCandidate *racer, s32 x, s32 y, s32 fontHeight);

#endif
