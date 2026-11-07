#include "audio.h"

u32 alCSeqSecToTicks(ALCSeq *sequence, register f32 seconds, u32 tempo) {
    return seconds * g_dCompressedSequenceMicrosecondsPerSecondToTicks *
           sequence->data->ticksPerQuarterNote / tempo;
}
