#include "audio.h"

void alCSPSetSeq(ALSeqPlayer *player, ALCSeq *sequence) {
    ALSequenceEvent event;

    event.type = 13;
    event.payload.sequence = sequence;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
