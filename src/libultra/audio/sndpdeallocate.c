#include "audio.h"

void alSndpDeallocate(ALSndPlayer *player, s16 sound) {
    register ALSoundState *states = player->states;

    if ((states + sound)->state == AL_STOPPED) {
        states[sound].sound = 0;
        if (sound == player->currentSound) {
            player->currentSound = AL_SNDP_INVALID_ID;
        }
    }
}
