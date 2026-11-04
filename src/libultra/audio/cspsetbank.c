#include "audio.h"

void alCSPSetBank(ALCSPlayer *player, ALBank *bank) {
    ALAudioEvent event;

    event.type = AL_SEQP_BANK_EVT;
    event.payload.bank = bank;
    alEvtqPostEvent(&player->eventQueue, &event, 0);
}
