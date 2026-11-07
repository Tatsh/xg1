#ifndef XG1_SPINNINGEFFECT_H
#define XG1_SPINNINGEFFECT_H

#include "ultratypes.h"

/* shortcut: only the accessed prefix is recovered, extend before allocating objects. */
typedef struct {
    u8 unknown[0x8C]; /* +0x00 */
    u32 texturePhase;
    u8 unknown90[4]; /* +0x90 */
    f32 angle;
    f32 angleStep;
} SpinningTrackEffect;

/** @ghidraAddress USA: 0x8010401c */
void AdvanceSpinningTrackEffect(SpinningTrackEffect *object, void *previous);

#endif
