#include "n64/libultra/include/audio.h"

s32 alSeqNextDelta(ALSeq *sequence, s32 *deltaTicks) {
    u8 *location;

    if (sequence->location >= sequence->base + sequence->byteLength) {
        return 0;
    }
    location = sequence->location;
    *deltaTicks = ReadMidiVariableLengthValue(sequence);
    sequence->location = location;
    return 1;
}
