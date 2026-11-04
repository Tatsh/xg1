#include "audio.h"

void alSndpPlay(ALSndPlayer *player) {
    ALAudioEvent event;
    ALSoundState *states = player->states;

    if ((states + player->currentSound)->state == AL_STOPPED) {
        event.type = AL_SOUND_PLAY_EVT;
        event.payload.sound.state = states + player->currentSound;
        alEvtqPostEvent(&player->eventQueue, &event, 0);
    }
}
