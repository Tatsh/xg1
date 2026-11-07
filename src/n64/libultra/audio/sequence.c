#include "audio.h"

s32 alCSeqGetTicks(ALCSeq *sequence) {
    return sequence->ticks;
}

s32 GetSequencePlayerState(ALCSPlayer *player) {
    return player->state;
}

s32 alSeqGetTicks(ALSeq *sequence) {
    return sequence->ticks;
}

void ClearAudioSynthPlayers(ALSynth *synthesizer) {
    synthesizer->head = 0;
}
