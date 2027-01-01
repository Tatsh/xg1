#include "audio.h"

enum { SOUND_VOLUME_FULL = 32767 };

s16 alSndpAllocate(ALSndPlayer *player, ALSound *sound) {
    s16 index;
    ALSoundState *states = player->states;

    for (index = 0; (s32)index < player->soundCount; index++) {
        if (!states[index].sound) {
            states[index].sound = sound;
            states[index].priority = AL_DEFAULT_PRIORITY;
            states[index].state = AL_STOPPED;
            states[index].pan = AL_PAN_CENTER;
            states[index].effectMix = AL_DEFAULT_FXMIX;
            states[index].pitch = 1.0f;
            states[index].volume = sound->volume * SOUND_VOLUME_FULL / AL_VOL_FULL;
            return index;
        }
    }
    return AL_SNDP_INVALID_ID;
}
