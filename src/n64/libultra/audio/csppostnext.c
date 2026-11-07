#include "audio.h"

void __CSPPostNextSeqEvent(ALCSPlayer *player) {
    ALAudioEvent event;
    s32 deltaTicks;

    if (player->state == AL_PLAYING && player->sequence) {
        if (__alCSeqNextDelta(player->sequence, &deltaTicks)) {
            event.type = AL_SEQ_REF_EVT;
            alEvtqPostEvent(&player->eventQueue,
                            &event,
                            (s32)((u32)player->microsecondsPerTick * (u32)deltaTicks));
        }
    }
}
