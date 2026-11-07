#include "audio.h"
#include "os.h"

void alSynAddPlayer(ALSynth *synthesizer, ALPlayer *player) {
    u32 interruptMask;

    interruptMask = osSetIntMask(OS_IM_NONE);
    player->sampleTime = synthesizer->currentSamples;
    player->next = synthesizer->head;
    synthesizer->head = player;
    osSetIntMask(interruptMask);
}
