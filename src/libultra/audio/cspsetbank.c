#include "audio.h"

void alCSPSetBank(ALSeqPlayer *player, ALBank *bank) {
    ALSequenceEvent event;

    event.type = 14;
    event.payload.bank = bank;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
