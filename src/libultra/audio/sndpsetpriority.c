#include "audio.h"

void alSndpSetPriority(ALSndPlayer *player, s16 sound, u8 priority) {
    register ALSoundState *states;

    states = player->states;
    states[sound].priority = priority;
}
