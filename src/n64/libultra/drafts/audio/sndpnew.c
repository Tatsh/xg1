#include "n64/libultra/drafts/audio/sndplayer.h"
#include "n64/libultra/include/audioinit.h"

void alSndpNew(ALSndPlayer *player, ALSndpConfig *config) {
    ALEventListItem *items;
    u32 index;
    ALSoundState *state;
    ALAudioEvent event;
    register s32 soundCount;

    soundCount = config->maxSounds;
    player->currentSound = AL_SNDP_INVALID_ID;
    player->frameMicroseconds = AL_SNDP_FRAME_MICROSECONDS;
    player->soundCount = soundCount;
    player->states = alHeapDBAlloc(0, 0, config->heap, 1, config->maxSounds * sizeof(ALSoundState));
    state = player->states;
    for (index = 0; index < (u32)config->maxSounds; index++) {
        state->sound = 0;
        state++;
    }
    items = alHeapDBAlloc(0, 0, config->heap, 1, config->maxEvents * sizeof(ALEventListItem));
    alEvtqNew(&player->eventQueue, items, config->maxEvents);
    player->player.next = 0;
    player->player.handler = ProcessSoundPlayerEvents;
    player->player.clientData = player;
    player->synthesizer = g_pAudioDriver;
    alSynAddPlayer(player->synthesizer, &player->player);
    event.type = SNDP_FRAME_EVENT;
    alEvtqPostEvent(&player->eventQueue, &event, player->frameMicroseconds);
    player->nextDeltaMicroseconds = alEvtqNextEvent(&player->eventQueue, &player->nextEvent);
}
