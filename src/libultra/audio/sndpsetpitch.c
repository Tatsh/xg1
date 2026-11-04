#include "audio.h"

void alSndpSetPitch(ALSndPlayer *player, f32 pitch) {
    ALAudioEvent event;
    ALSoundState *states = player->states;

    event.type = AL_SOUND_PITCH_EVT;
    event.payload.sound.state = &states[player->currentSound];
    event.payload.sound.value.pitch = pitch;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
