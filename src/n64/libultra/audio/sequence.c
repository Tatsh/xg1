#include "n64/libultra/include/audio.h"

s32 alCSeqGetTicks(ALCSeq *sequence) {
    return sequence->ticks;
}

s32 alCSPGetState(ALCSPlayer *player) {
    return player->state;
}

s32 alSeqGetTicks(ALSeq *sequence) {
    return sequence->ticks;
}

void ClearAudioSynthPlayers(ALSynth *synthesizer) {
    synthesizer->head = 0;
}
