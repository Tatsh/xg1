#include "audio.h"

void alSndpStop(ALSndPlayer *player) {
    ALAudioEvent event;
    ALSoundState *states = player->states;

    event.type = AL_SOUND_STOP_EVT;
    event.payload.sound.state = &states[player->currentSound];
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
