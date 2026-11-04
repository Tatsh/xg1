#include "audio.h"

void alCSPSetChlPriority(ALSeqPlayer *player, u8 channel, u8 priority) {
    ALSequenceEvent event;

    event.type = 12;
    event.payload.channelPriority.channel = channel;
    event.payload.channelPriority.priority = priority;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
