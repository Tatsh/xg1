#include "n64/libultra/include/audio.h"

f32 alSeqTicksToSec(ALSeq *sequence, s32 ticks, u32 tempo) {
    return (f32)((f64)((f32)ticks * (f32)tempo) /
                 ((f64)(f32)sequence->division * g_dMidiMicrosecondsPerSecondToSeconds));
}
