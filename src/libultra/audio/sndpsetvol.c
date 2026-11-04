#include "audio.h"

void alSndpSetVol(ALSndPlayer *player, s16 volume) {
    ALAudioEvent event;
    ALSoundState *states = player->states;

    event.type = AL_SOUND_VOLUME_EVT;
    event.payload.sound.state = &states[player->currentSound];
    event.payload.sound.value.volume = volume;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
