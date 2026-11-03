#include "audio.h"

s32 alSndpGetState(ALSndPlayer *player) {
    ALSoundState *states = player->states;

    return (states + player->currentSound)->state;
}
