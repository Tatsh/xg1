#include "n64/libultra/include/audio.h"
#include "n64/libultra/include/cseqnext.h"

void alCSeqNewMarker(ALCSeq *sequence, ALCSeqMarker *marker, u32 targetTicks) {
    ALAudioEvent event;
    ALCSeq scan;
    s32 track;

    alCSeqNew(&scan, (u8 *)sequence->data);
    do {
        marker->activeTrackMask = scan.activeTrackMask;
        marker->ticks = scan.ticks;
        marker->lastDeltaTicks = scan.lastDeltaTicks;
        for (track = 0; track < AL_CSEQ_TRACK_COUNT; track++) {
            marker->trackCursors[track] = scan.trackCursors[track];
            marker->backReferenceCursors[track] = scan.backReferenceCursors[track];
            marker->backReferenceBytesRemaining[track] = scan.backReferenceBytesRemaining[track];
            marker->runningStatus[track] = scan.runningStatus[track];
            marker->trackDeltaTicks[track] = scan.trackDeltaTicks[track];
        }
        alCSeqNextEvent(&scan, &event);
    } while (event.type != AL_SEQ_END_EVT && scan.ticks < targetTicks);
}
