#include "audio.h"

void alCSPStop(ALSeqPlayer *player) {
    ALAudioEvent event;

    event.type = AL_SEQP_STOPPING_EVT;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
