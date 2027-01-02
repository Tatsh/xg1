#ifndef XG1_N64_TRACKFLASHUPDATE_H
#define XG1_N64_TRACKFLASHUPDATE_H

/**
 * @file
 * Per-frame update of intermittent track flashes.
 */

#include "n64/effect/trackflashrender.h"

/** Advance a flash sequence and propagate its current opacity to selected cameras.
 * With positive remaining pulses, subtract the signed decay step from opacity. When opacity
 * becomes nonpositive, decrement the pulse count. Remaining pulses restart at opacity 255,
 * decay random(32)+8, and two independent random(2) orientation flags. Completing the last
 * pulse clears opacity and records the current simulation tick. Intermediate pulses are silent
 * and do not refresh the sequence tick.
 * Otherwise require lastVisibleTick at least tick minus three. If lastSequenceTick is earlier
 * than tick minus 300, draw random(256). Values below 16, 64, 128, and 144 select one, two,
 * three, and four pulses respectively; other values select zero. A nonempty sequence receives
 * the same randomised pulse initialisation and queues sample 48 at unit pitch and volume,
 * centred pan, and zero effects. Every recently visible inactive update records the current
 * tick, including when no sequence starts or no random draw was eligible.
 * Finally copy raw signed opacity, without clamping, to each active camera whose selected
 * flash identifier matches the object's current identifier. Matching cameras are updated even
 * when pulse processing was skipped. Helpers may alter fields, tick, or active camera count;
 * subsequent reads observe those changes.
 * @param object Writable complete flash allocation with initialised timer and pulse fields.
 * @param previous Unused predecessor supplied by scene traversal; may be null.
 * @pre Camera count is zero through four, or negative for no camera writes. Object and camera
 * storage remain valid and do not overlap. Signed opacity subtraction and tick subtraction by
 * three and 300 fit s32. Random and sound services are initialised. Calls are serial with flash
 * rendering and camera selection. Inherited unfinished fields are preserved.
 * @ghidraAddress USA: 0x80100a6c
 */
void UpdateIntermittentTrackFlash(IntermittentTrackFlash *object, SceneObject *previous);

#endif
