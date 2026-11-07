#include <stddef.h>

#include "audio.h"

void __unmapVoice(ALSeqPlayer *player, ALVoice *voice) {
    ALSequenceVoice *previous = 0;
    ALSequenceVoice *state = player->activeVoiceHead;
    ALSequenceVoice *target = (ALSequenceVoice *)((u8 *)voice - offsetof(ALSequenceVoice, voice));

    while (state) {
        if (state == target) {
            if (previous) {
                previous->next = state->next;
            } else {
                player->activeVoiceHead = state->next;
            }
            if (state == player->activeVoiceTail) {
                player->activeVoiceTail = previous;
            }
            state->next = player->freeVoices;
            player->freeVoices = state;
            return;
        }
        previous = state;
        state = state->next;
    }
}
