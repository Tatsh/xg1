#include "audio.h"

void alCSPStop(ALSeqPlayer *player) {
    ALSequenceEvent event;

    event.type = 17;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
