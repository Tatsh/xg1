#include "audio.h"

void alCSPPlay(ALCSPlayer *player) {
    ALAudioEvent event;

    event.type = AL_SEQP_PLAY_EVT;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
