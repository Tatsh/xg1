#include "audio.h"

void alCSPPlay(ALSeqPlayer *player) {
    ALSequenceEvent event;

    event.type = 15;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
