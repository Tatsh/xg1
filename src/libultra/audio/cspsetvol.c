#include "audio.h"

void alCSPSetVol(ALSeqPlayer *player, s16 volume) {
    ALSequenceEvent event;

    event.type = 10;
    event.payload.volume = volume;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
