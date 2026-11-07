#include "audio.h"

s16 __vsVol(ALSequenceVoice *voice, ALSeqPlayer *player) {
    u32 voiceVolume;
    u32 channelVolume;

    voiceVolume = (voice->tremoloVolume * voice->velocity * voice->envelopeGain) >> 6;
    channelVolume =
        (player->channels[voice->channel].volume * voice->sound->volume * player->volume) >> 14;
    voiceVolume = (voiceVolume * channelVolume) >> 15;
    return voiceVolume;
}
