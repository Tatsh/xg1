#include "n64/libultra/drafts/audio/cspmidimsg.h"
#include "n64/libultra/include/audioinit.h"

enum {
    CSP_INITIAL_CHANNEL_MASK = 0xff,
    CSP_INITIAL_VOLUME = 0x7fff,
    CSP_FRAME_MICROSECONDS = 16000
};

void alCSPNew(ALCSPlayer *player, ALSeqpConfig *config) {
    ALSequenceVoice *voices;
    ALSequenceVoice *voice;
    s32 index;
    ALEventListItem *events;
    ALHeap *heap = config->heap;

    player->bank = 0;
    player->sequence = 0;
    player->synthesizer = g_pAudioDriver;
    player->channelMask = CSP_INITIAL_CHANNEL_MASK;
    player->microsecondsPerTick = CSP_DEFAULT_MICROSECONDS_PER_TICK;
    player->nextDeltaMicroseconds = 0;
    player->state = AL_STOPPED;
    player->volume = CSP_INITIAL_VOLUME;
    player->frameMicroseconds = CSP_FRAME_MICROSECONDS;
    player->currentMicroseconds = 0;
    player->initOscillator = config->initOsc;
    player->updateOscillator = config->updateOsc;
    player->stopOscillator = config->stopOsc;
    player->nextEvent.type = AL_SEQP_API_EVT;
    player->channelCount = config->maxChannels;

    player->channels = alHeapDBAlloc(0, 0, heap, config->maxChannels, sizeof(ALChanState));
    __initChanState((ALSeqPlayer *)player);

    voices = alHeapDBAlloc(0, 0, heap, config->maxVoices, sizeof(ALSequenceVoice));
    player->freeVoices = 0;
    for (index = 0; index < config->maxVoices; index++) {
        voice = &voices[index];
        voice->next = player->freeVoices;
        player->freeVoices = voice;
    }
    player->activeVoiceHead = 0;
    player->activeVoiceTail = 0;

    events = alHeapDBAlloc(0, 0, heap, config->maxEvents, sizeof(ALEventListItem));
    alEvtqNew(&player->eventQueue, events, config->maxEvents);
    player->player.next = 0;
    player->player.handler = HandleCompressedSequencePlayerEvents;
    player->player.clientData = player;
    alSynAddPlayer(g_pAudioDriver, &player->player);
}
