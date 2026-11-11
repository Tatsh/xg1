#include "n64/libultra/include/audio.h"

void alSeqNewMarker(ALSeq *sequence, ALSeqMarker *marker, u32 targetTicks) {
    ALAudioEvent event;
    u8 *savedLocation;
    u8 *markerLocation;
    s32 savedTicks;
    s32 markerTicks;
    u32 currentTicks;
    s16 markerStatus;
    s16 savedStatus;

    if (targetTicks == 0) {
        marker->location = sequence->trackStart;
        marker->lastStatus = 0;
        marker->ticks = 0;
        marker->nextEventTicks = 0;
        return;
    }

    savedLocation = sequence->location;
    savedStatus = sequence->lastStatus;
    savedTicks = sequence->ticks;
    sequence->lastStatus = 0;
    sequence->ticks = 0;
    sequence->location = sequence->trackStart;
    currentTicks = 0;
    do {
        markerLocation = sequence->location;
        markerStatus = sequence->lastStatus;
        markerTicks = currentTicks;
        alSeqNextEvent(sequence, &event);
        if (event.type == AL_SEQ_END_EVT) {
            markerLocation = sequence->location;
            markerStatus = sequence->lastStatus;
            markerTicks = sequence->ticks;
            break;
        }
        currentTicks = sequence->ticks;
    } while (currentTicks < targetTicks);

    marker->location = markerLocation;
    marker->lastStatus = markerStatus;
    marker->ticks = markerTicks;
    marker->nextEventTicks = sequence->ticks;
    sequence->location = savedLocation;
    sequence->lastStatus = savedStatus;
    sequence->ticks = savedTicks;
}
