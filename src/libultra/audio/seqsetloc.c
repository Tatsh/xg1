#include "audio.h"

void alSeqSetLoc(ALSeq *sequence, ALSeqMarker *marker) {
    sequence->location = marker->location;
    sequence->lastStatus = marker->lastStatus;
    sequence->ticks = marker->ticks;
}
