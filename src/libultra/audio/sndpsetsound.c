#include "audio.h"

void alSndpSetSound(ALSndPlayer *player, s16 sound) {
    player->currentSound = sound;
}
