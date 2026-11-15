#include "n64/libultra/include/audio.h"

f32 alCSeqTicksToSec(ALCSeq *sequence, s32 ticks, u32 tempo) {
    return (f32)((f64)((f32)ticks * (f32)tempo) /
                 ((f64)(f32)sequence->data->ticksPerQuarterNote *
                  g_dCompressedSequenceMicrosecondsPerSecondToSeconds));
}
