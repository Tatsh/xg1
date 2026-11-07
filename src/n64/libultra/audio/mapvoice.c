#include "audio.h"

ALSequenceVoice *__mapVoice(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    ALSequenceVoice *voice = player->freeVoices;

    if (voice) {
        player->freeVoices = voice->next;
        voice->next = 0;
        if (!player->activeVoiceHead) {
            player->activeVoiceHead = voice;
        } else {
            player->activeVoiceTail->next = voice;
        }
        player->activeVoiceTail = voice;
        voice->channel = channel;
        voice->key = key;
        voice->velocity = velocity;
        voice->voice.clientData = voice;
    }
    return voice;
}
