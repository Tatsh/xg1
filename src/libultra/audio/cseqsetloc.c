#include "audio.h"

void alCSeqSetLoc(ALCSeq *sequence, ALCSeqMarker *marker) {
    s32 track;

    sequence->activeTrackMask = marker->activeTrackMask;
    sequence->ticks = marker->ticks;
    sequence->lastDeltaTicks = marker->lastDeltaTicks;
    for (track = 0; track < AL_CSEQ_TRACK_COUNT; track++) {
        sequence->trackCursors[track] = marker->trackCursors[track];
        sequence->backReferenceCursors[track] = marker->backReferenceCursors[track];
        sequence->backReferenceBytesRemaining[track] = marker->backReferenceBytesRemaining[track];
        sequence->runningStatus[track] = marker->runningStatus[track];
        sequence->trackDeltaTicks[track] = marker->trackDeltaTicks[track];
    }
}
