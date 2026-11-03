#include "audio.h"

u32 alCSeqGetTicks(ALCSeq *sequence) {
    return sequence->ticks;
}

s32 GetSequencePlayerState(ALSeqPlayer *player) {
    return player->state;
}

u32 alSeqGetTicks(ALSeq *sequence) {
    return sequence->ticks;
}

void ClearAudioSynthPlayers(ALSynth *synthesizer) {
    synthesizer->head = 0;
}
