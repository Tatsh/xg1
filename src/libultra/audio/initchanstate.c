#include "audio.h"

void __initChanState(ALSeqPlayer *player) {
    s32 channel;

    for (channel = 0; channel < player->channelCount; ++channel) {
        player->channels[channel].instrument = 0;
        __resetPerfChanState(player, channel);
    }
}
