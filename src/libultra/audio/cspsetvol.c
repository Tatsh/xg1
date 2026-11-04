#include "audio.h"

void alCSPSetVol(ALSeqPlayer *player, s16 volume) {
    ALAudioEvent event;

    event.type = AL_SEQP_VOL_EVT;
    event.payload.volume = volume;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
