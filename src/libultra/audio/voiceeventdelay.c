#include "audio.h"

s32 CalculateSequenceVoiceEventDelay(ALSequenceVoice *voice, s32 currentMicroseconds) {
    s32 delay = (s32)((u32)voice->envelopeEndMicroseconds - (u32)currentMicroseconds);

    if (delay >= 0) {
        return delay;
    }
    return 1000;
}
