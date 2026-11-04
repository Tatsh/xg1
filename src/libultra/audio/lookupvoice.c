#include "audio.h"

ALSequenceVoice *__lookupVoice(ALSeqPlayer *player, u8 key, u8 channel) {
    ALSequenceVoice *voice;

    for (voice = player->activeVoiceHead; voice; voice = voice->next) {
        if (voice->key == key && voice->channel == channel && voice->phase != AL_PHASE_RELEASE &&
            voice->phase != AL_PHASE_SUSTREL) {
            return voice;
        }
    }
    return 0;
}
