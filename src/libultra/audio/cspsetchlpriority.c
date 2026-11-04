#include "audio.h"

void alCSPSetChlPriority(ALSeqPlayer *player, u8 channel, u8 priority) {
    ALAudioEvent event;

    event.type = AL_SEQP_PRIORITY_EVT;
    event.payload.channelPriority.channel = channel;
    event.payload.channelPriority.priority = priority;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
