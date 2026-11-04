#include "audio.h"

enum { DEFAULT_PITCH_BEND_RANGE_CENTS = 200 };

void __resetPerfChanState(ALSeqPlayer *player, s32 channel) {
    player->channels[channel].effectId = AL_FX_NONE;
    player->channels[channel].effectMix = AL_DEFAULT_FXMIX;
    player->channels[channel].pan = AL_PAN_CENTER;
    player->channels[channel].volume = AL_VOL_FULL;
    player->channels[channel].priority = AL_DEFAULT_PRIORITY;
    player->channels[channel].sustain = 0;
    player->channels[channel].pitchBendRange = DEFAULT_PITCH_BEND_RANGE_CENTS;
    player->channels[channel].pitchBend = 1.0f;
}
