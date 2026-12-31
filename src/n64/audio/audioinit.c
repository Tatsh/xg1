#include "n64/audio/audioinit.h"

#include "common/memory.h"

void InitializeGameAudioRuntime(void) {
    s32 size;
    s32 sequenceSize;
    s32 index;
    s32 frequency;
    f32 samples;

    osCreateMesgQueue(
        &g_sAudioDmaCompletionQueue, g_apAudioDmaCompletionMessages, GAME_AUDIO_DMA_MESSAGE_COUNT);
    osCreateMesgQueue(
        &g_sMusicSequenceDmaCompletionQueue, &g_pMusicSequenceDmaCompletionMessage, 1);
    alHeapInit(&g_sAudioSampleHeap,
               AllocateMainResourceArena(GAME_AUDIO_HEAP_BYTES),
               GAME_AUDIO_HEAP_BYTES);
    g_pAudioCommandBufferBase = AllocateMainResourceArena(GAME_AUDIO_COMMAND_BYTES);
    g_apAudioTasks[0] = AllocateMainResourceArena(sizeof(OSTask));
    g_apAudioTasks[1] = AllocateMainResourceArena(sizeof(OSTask));
    g_apAudioOutputBuffers[0] = AllocateMainResourceArena(GAME_AUDIO_OUTPUT_BYTES);
    g_apAudioOutputBuffers[1] = AllocateMainResourceArena(GAME_AUDIO_OUTPUT_BYTES);
    g_apAudioOutputBuffers[2] = AllocateMainResourceArena(GAME_AUDIO_OUTPUT_BYTES);

    size = g_dwMusicControlRomBytes;
    g_pMelodicCtl = AllocateMainResourceArena(size);
    osWritebackDCacheAll();
    osPiStartDma(&g_sAudioBankDmaMessage,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 g_dwMusicControlRomAddress,
                 g_pMelodicCtl,
                 size,
                 &g_sAudioDmaCompletionQueue);
    osRecvMesg(&g_sAudioDmaCompletionQueue, 0, OS_MESG_BLOCK);

    size = g_dwSoundEffectControlRomBytes;
    g_pSfxCtl = AllocateMainResourceArena(size);
    osWritebackDCacheAll();
    osPiStartDma(&g_sAudioBankDmaMessage,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 g_dwSoundEffectControlRomAddress,
                 g_pSfxCtl,
                 size,
                 &g_sAudioDmaCompletionQueue);
    osRecvMesg(&g_sAudioDmaCompletionQueue, 0, OS_MESG_BLOCK);

    g_pMusicSequenceFile = AllocateMainResourceArena(sizeof(u16) + sizeof(s16));
    osWritebackDCacheAll();
    osPiStartDma(&g_sAudioBankDmaMessage,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 g_dwSequenceArchiveRomAddress,
                 g_pMusicSequenceFile,
                 sizeof(u16) + sizeof(s16),
                 &g_sAudioDmaCompletionQueue);
    osRecvMesg(&g_sAudioDmaCompletionQueue, 0, OS_MESG_BLOCK);
    sequenceSize =
        g_pMusicSequenceFile->sequenceCount * sizeof(ALSeqData) + sizeof(u16) + sizeof(s16);
    /* The arena allocation for the initial directory header is deliberately not reclaimed. */
    g_pMusicSequenceFile = AllocateMainResourceArena(sequenceSize);
    osWritebackDCacheAll();
    osPiStartDma(&g_sAudioBankDmaMessage,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 g_dwSequenceArchiveRomAddress,
                 g_pMusicSequenceFile,
                 sequenceSize,
                 &g_sAudioDmaCompletionQueue);
    osRecvMesg(&g_sAudioDmaCompletionQueue, 0, OS_MESG_BLOCK);
    alSeqFileNew(g_pMusicSequenceFile, g_dwSequenceArchiveRomAddress);

    frequency = osAiSetFrequency(GAME_AUDIO_OUTPUT_RATE);
    samples = frequency * g_flAudioFrameDuration;
    g_sAudioSynthConfig.outputRate = frequency;
    g_nAudioNominalFrameSampleCount = (s32)samples;
    if ((f32)g_nAudioNominalFrameSampleCount < samples) {
        g_nAudioNominalFrameSampleCount++;
    }
    if (g_nAudioNominalFrameSampleCount & (GAME_AUDIO_SAMPLE_ALIGNMENT - 1)) {
        g_nAudioNominalFrameSampleCount =
            (g_nAudioNominalFrameSampleCount & -GAME_AUDIO_SAMPLE_ALIGNMENT) +
            GAME_AUDIO_SAMPLE_ALIGNMENT;
    }
    g_sAudioSynthConfig.maxVVoices = GAME_AUDIO_VIRTUAL_VOICES;
    g_sAudioSynthConfig.maxPVoices = GAME_AUDIO_PHYSICAL_VOICES;
    g_sAudioSynthConfig.maxUpdates = GAME_AUDIO_EVENT_COUNT;
    g_sAudioSynthConfig.dmaproc = InitializeAudioSampleDmaCache;
    g_sAudioSynthConfig.heap = &g_sAudioSampleHeap;
    g_sAudioSynthConfig.fxType = GAME_AUDIO_EFFECT_NONE;
    g_sAudioSynthConfig.params = g_anAudioSynthEffectParameters;
    g_nAudioMinimumFrameSampleCount = g_nAudioNominalFrameSampleCount - GAME_AUDIO_SAMPLE_ALIGNMENT;
    alInit(&g_sAudioSynthesizer, &g_sAudioSynthConfig);

    g_sMusicSequencePlayerConfig.maxVoices = GAME_AUDIO_MUSIC_VOICES;
    g_sMusicSequencePlayerConfig.maxEvents = GAME_AUDIO_EVENT_COUNT;
    g_sMusicSequencePlayerConfig.maxChannels = GAME_AUDIO_MUSIC_CHANNELS;
    g_sMusicSequencePlayerConfig.heap = &g_sAudioSampleHeap;
    g_sMusicSequencePlayerConfig.initOsc = 0;
    g_sMusicSequencePlayerConfig.updateOsc = 0;
    g_sMusicSequencePlayerConfig.stopOsc = 0;
    alCSPNew(g_pMusicSequencePlayer, &g_sMusicSequencePlayerConfig);
    alBnkfNew(g_pMelodicCtl, g_dwMusicSampleRomAddress);
    g_pMelodicBank = g_pMelodicCtl->banks[0];
    alCSPSetBank(g_pMusicSequencePlayer, g_pMelodicBank);
    for (index = 0; index < GAME_AUDIO_MUSIC_CHANNELS; index++) {
        alCSPSetChlPriority(
            g_pMusicSequencePlayer, (u8)index, (u8)(GAME_AUDIO_MUSIC_CHANNELS - index));
    }
    g_sSoundEffectPlayerConfig.maxSounds = SOUND_EFFECT_SLOT_COUNT;
    g_sSoundEffectPlayerConfig.maxEvents = GAME_AUDIO_EVENT_COUNT;
    g_sSoundEffectPlayerConfig.heap = &g_sAudioSampleHeap;
    alSndpNew(g_pSoundEffectsPlayer, &g_sSoundEffectPlayerConfig);
    alBnkfNew(g_pSfxCtl, g_dwSoundEffectSampleRomAddress);
    g_pSfxBank = g_pSfxCtl->banks[0];
    g_pSoundEffectInstrument = g_pSfxBank->instruments[0];
    g_pbMusicSequenceDmaBuffer = AllocateMainResourceArena(GAME_AUDIO_SEQUENCE_BYTES);
    SetMusicMasterVolume(g_nConfiguredMusicVolume);
    SetMusicFadeDurations(GAME_AUDIO_FADE_STOP_TICKS, 0);
    for (index = 0; index < SOUND_EFFECT_SLOT_COUNT; index++) {
        g_adActiveSoundEffectSlots[index].state = SOUND_EFFECT_SLOT_FREE;
        g_adPendingSoundEffectSlots[index].state = SOUND_EFFECT_SLOT_FREE;
        g_adPendingSoundEffectSlots[index].soundId = AL_SNDP_INVALID_ID;
    }
    SetGeneralSoundEffectVolumeScale(g_nConfiguredSoundEffectVolume);
}
