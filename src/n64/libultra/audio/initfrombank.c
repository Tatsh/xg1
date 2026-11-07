#include "audio.h"

void __initFromBank(ALSeqPlayer *player, ALBank *bank) {
    ALInstrument *instrument;
    s32 program;
    s32 channel;

    program = 0;
    do {
        instrument = bank->instruments[program];
        program++;
    } while (!instrument);
    for (channel = 0; channel < player->channelCount; channel++) {
        __resetPerfChanState(player, channel);
        __setInstChanState(player, instrument, channel);
    }
    if (bank->percussion) {
        __resetPerfChanState(player, channel);
        __setInstChanState(player, bank->percussion, AL_MIDI_PERCUSSION_CHANNEL);
    }
}
