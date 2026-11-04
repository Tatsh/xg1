#include "audio.h"

void alSndpSetPan(ALSndPlayer *player, u8 pan) {
    ALAudioEvent event;
    ALSoundState *states = player->states;

    event.type = AL_SOUND_PAN_EVT;
    event.payload.sound.value.pan = pan;
    event.payload.sound.state = &states[player->currentSound];
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
