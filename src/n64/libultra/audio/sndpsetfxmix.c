#include "audio.h"

void alSndpSetFXMix(ALSndPlayer *player, u8 effectMix) {
    ALAudioEvent event;
    ALSoundState *states = player->states;

    event.type = AL_SOUND_EFFECT_MIX_EVT;
    event.payload.sound.state = &states[player->currentSound];
    event.payload.sound.value.effectMix = effectMix;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
