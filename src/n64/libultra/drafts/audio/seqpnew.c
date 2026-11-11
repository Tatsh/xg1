#include "n64/libultra/drafts/audio/seqmidimsg.h"
#include "n64/libultra/include/audioinit.h"

enum {
    SEQP_INITIAL_CHANNEL_MASK = 0xff,
    SEQP_INITIAL_VOLUME = 0x7fff,
    SEQP_FRAME_MICROSECONDS = 16000
};

void alSeqpNew(ALSeqPlayer *player, ALSeqpConfig *config) {
    ALSequenceVoice *voices;
    ALSequenceVoice *voice;
    ALHeap *heap = config->heap;
    s32 index;

    player->currentMicroseconds = 0;
    player->sequence = 0;
    player->synthesizer = g_pAudioDriver;
    player->channelMask = SEQP_INITIAL_CHANNEL_MASK;
    player->microsecondsPerTick = SEQP_DEFAULT_MICROSECONDS_PER_TICK;
    player->nextDeltaMicroseconds = 0;
    player->state = AL_STOPPED;
    player->volume = SEQP_INITIAL_VOLUME;
    player->debugFlags = config->debugFlags;
    player->frameMicroseconds = SEQP_FRAME_MICROSECONDS;
    player->bank = 0;
    player->initOscillator = config->initOsc;
    player->updateOscillator = config->updateOsc;
    player->stopOscillator = config->stopOsc;
    player->loopStart = 0;
    player->loopEnd = 0;
    player->loopCount = 0;
    player->nextEvent.type = AL_SEQP_API_EVT;
    player->channelCount = config->maxChannels;

    player->channels = alHeapDBAlloc(0, 0, heap, config->maxChannels, sizeof(ALChanState));
    __initChanState(player);

    voices = alHeapDBAlloc(0, 0, heap, config->maxVoices, sizeof(ALSequenceVoice));
    player->freeVoices = 0;
    voice = voices;
    for (index = 0; index < config->maxVoices; ++index) {
        voice->next = player->freeVoices;
        player->freeVoices = voice;
        ++voice;
    }
    player->activeVoiceHead = 0;
    player->activeVoiceTail = 0;

    alEvtqNew(&player->eventQueue,
              alHeapDBAlloc(0, 0, heap, config->maxEvents, sizeof(ALEventListItem)),
              config->maxEvents);
    player->player.next = 0;
    player->player.handler = HandleStandardSequencePlayerEvents;
    player->player.clientData = player;
    alSynAddPlayer(g_pAudioDriver, &player->player);
}
