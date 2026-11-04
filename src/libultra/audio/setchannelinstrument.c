#include "audio.h"

void SetSequenceChannelInstrument(ALSeqPlayer *player, ALInstrument *instrument, s32 channel) {
    player->channels[channel].instrument = instrument;
    player->channels[channel].pan = instrument->pan;
    player->channels[channel].volume = instrument->volume;
    player->channels[channel].priority = instrument->priority;
    player->channels[channel].pitchBendRange = instrument->pitchBendRange;
}
