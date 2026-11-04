#include "audio.h"

void __postNextSeqEvent(ALSeqPlayer *player) {
    ALAudioEvent event;
    s32 deltaTicks;
    ALSeq *sequence = player->sequence;

    if (player->state == AL_PLAYING && sequence) {
        if (alSeqNextDelta(sequence, &deltaTicks)) {
            if (player->loopCount) {
                if ((s32)((u32)alSeqGetTicks(sequence) + (u32)deltaTicks) >=
                    player->loopEnd->nextEventTicks) {
                    alSeqSetLoc(sequence, player->loopStart);
                    if (player->loopCount != AL_LOOP_FOREVER) {
                        player->loopCount = (s32)((u32)player->loopCount - 1U);
                    }
                }
            }
            event.type = AL_SEQ_REF_EVT;
            alEvtqPostEvent(&player->eventQueue,
                            &event,
                            (s32)((u32)player->microsecondsPerTick * (u32)deltaTicks));
        }
    }
}
