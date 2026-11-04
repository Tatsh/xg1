#include "audio.h"

void alCSeqGetLoc(ALCSeq *sequence, ALCSeqMarker *marker) {
    s32 track;

    marker->activeTrackMask = sequence->activeTrackMask;
    marker->ticks = sequence->ticks;
    marker->lastDeltaTicks = sequence->lastDeltaTicks;
    for (track = 0; track < AL_CSEQ_TRACK_COUNT; track++) {
        marker->trackCursors[track] = sequence->trackCursors[track];
        marker->backReferenceCursors[track] = sequence->backReferenceCursors[track];
        marker->backReferenceBytesRemaining[track] = sequence->backReferenceBytesRemaining[track];
        marker->runningStatus[track] = sequence->runningStatus[track];
        marker->trackDeltaTicks[track] = sequence->trackDeltaTicks[track];
    }
}
