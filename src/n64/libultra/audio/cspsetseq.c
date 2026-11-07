#include "audio.h"

void alCSPSetSeq(ALCSPlayer *player, ALCSeq *sequence) {
    ALAudioEvent event;

    event.type = AL_SEQP_SEQ_EVT;
    event.payload.sequence = sequence;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
