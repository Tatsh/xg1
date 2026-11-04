#include "audio.h"

u32 alSeqSecToTicks(ALSeq *sequence, register f32 seconds, u32 tempo) {
    return seconds * g_dMidiMicrosecondsPerSecondToTicks * sequence->division / tempo;
}
