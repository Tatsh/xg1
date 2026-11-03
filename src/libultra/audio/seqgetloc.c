#include "audio.h"

void alSeqGetLoc(ALSeq *sequence, ALSeqMarker *marker) {
    marker->location = sequence->location;
    marker->lastStatus = sequence->lastStatus;
    marker->ticks = sequence->ticks;
}
