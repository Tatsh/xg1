#ifndef XG1_N64_RACERCHEATBILLBOARD_H
#define XG1_N64_RACERCHEATBILLBOARD_H

/**
 * @file
 * Rendering of the camera-facing billboard drawn over a racer by the name cheat.
 */

#include "n64/race/camera.h"
#include "ultratypes.h"

struct RacerPhysicsStateCandidate;

/** Render the racer cheat billboard facing a camera's eye.
 * In forced mode, draw only for the selected name-cheat racer outside solo-score mode.
 * Forced billboards receive a nonuniform scale and a 16-unit upward offset before
 * the orientation and camera-relative translation. The packed matrix is submitted
 * to the current viewport bank, followed by the cheat-artwork display list.
 * @param racer Readable racer with chassis endpoints, up vector, and sound racer index.
 * @param camera Readable base camera state with a valid eye position.
 * @param force Nonzero requests the filtered, scaled billboard mode.
 * @pre Graphics matrix and command buffers have capacity for one entry.
 * @ghidraAddress USA: 0x8005e054
 */
void RenderRacerCheatBillboard(struct RacerPhysicsStateCandidate *racer,
                               RacerCameraState *camera,
                               s32 force);

#endif
