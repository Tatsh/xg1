#include "audio.h"

u8 CalculateSequenceVoicePan(ALSequenceVoice *voice, ALSeqPlayer *player) {
    s32 pan = player->channels[voice->channel].pan + voice->sound->pan - AL_PAN_CENTER;

    if (pan <= AL_PAN_LEFT) {
        pan = AL_PAN_LEFT;
    }
    if (pan >= AL_PAN_RIGHT) {
        pan = AL_PAN_RIGHT;
    }
    return pan;
}
