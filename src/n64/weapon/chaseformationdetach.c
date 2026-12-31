#include "n64/weapon/chaseformation.h"

void DetachChaseFormationFromTrackSurface(SixRacerChaseFormationState *state) {
    s32 i;

    for (i = 0; i < state->memberCount; i++) {
        OffsetRacerAwayFromTrackSurface(state->members[i].racer);
    }
}
