#include "n64/libultra/include/audio.h"

char __alCSeqNextDelta(ALCSeq *sequence, s32 *deltaTicks) {
    u32 leastDelta = (u32)-1;
    u32 elapsed = sequence->lastDeltaTicks;
    s32 track;

    if (sequence->activeTrackMask == 0) {
        return 0;
    }
    for (track = 0; track < AL_CSEQ_TRACK_COUNT; track++) {
        if ((sequence->activeTrackMask >> track) & 1) {
            if (sequence->subtractPreviousDelta) {
                sequence->trackDeltaTicks[track] -= elapsed;
            }
            if (sequence->trackDeltaTicks[track] < leastDelta) {
                leastDelta = sequence->trackDeltaTicks[track];
            }
        }
    }
    sequence->subtractPreviousDelta = 0;
    *deltaTicks = leastDelta;
    return 1;
}
