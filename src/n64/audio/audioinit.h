#ifndef XG1_N64_AUDIOINIT_H
#define XG1_N64_AUDIOINIT_H

/**
 * @file
 * Audio resource sizes, the queues, heaps, and player configurations of the game audio, and its
 * initialisation.
 */

#include "n64/audio/soundeffectupdate.h"
#include "n64/libultra/include/audioinit.h"
#include "n64/libultra/include/io.h"

/** Resources allocated once by the game audio initialiser. */
enum {
    GAME_AUDIO_DMA_MESSAGE_COUNT = 200, /*!< Shared sample and bank DMA completion capacity. */
    GAME_AUDIO_HEAP_BYTES = 40960,      /*!< Synthesiser and player heap size in bytes. */
    GAME_AUDIO_COMMAND_BYTES = 12000,   /*!< Capacity of the RSP audio command buffer in bytes. */
    GAME_AUDIO_OUTPUT_BYTES = 2048,     /*!< Capacity of each stereo output buffer in bytes. */
    GAME_AUDIO_OUTPUT_BUFFER_COUNT = 3, /*!< Stereo buffers rotated between synthesis and AI. */
    GAME_AUDIO_TASK_COUNT = 2,          /*!< RSP task descriptors rotated between frames. */
    GAME_AUDIO_SEQUENCE_BYTES = 20480,  /*!< Compressed sequence DMA buffer capacity in bytes. */
    GAME_AUDIO_OUTPUT_RATE = 22050,     /*!< Requested AI output frequency in hertz. */
    GAME_AUDIO_SAMPLE_ALIGNMENT = 16,   /*!< Synthesiser output block size in stereo samples. */
    GAME_AUDIO_VIRTUAL_VOICES = 32,     /*!< Requested synthesiser virtual voice capacity. */
    GAME_AUDIO_PHYSICAL_VOICES = 24,    /*!< Synthesiser physical voice capacity. */
    GAME_AUDIO_EVENT_COUNT = 256,       /*!< Parameter updates and events allocated per player. */
    GAME_AUDIO_MUSIC_VOICES = 16,       /*!< Maximum simultaneous compressed-sequence voices. */
    GAME_AUDIO_MUSIC_CHANNELS = 16,     /*!< MIDI channels with descending voice priorities. */
    GAME_AUDIO_FADE_STOP_TICKS = 120,   /*!< Default music stop-fade duration in update ticks. */
    GAME_AUDIO_EFFECT_NONE = 0 /*!< Synthesiser effect selector for direct auxiliary-bus output. */
};

/** Shared bank and sample DMA completion queue.
 * @ghidraAddress USA: 0x80159bc8
 */
extern OSMesgQueue g_sAudioDmaCompletionQueue;
/** PI request slots used by outstanding sample cache transfers.
 * The slot index is the outstanding sample DMA count before increment.
 * @ghidraAddress USA: 0x8015a058
 */
extern OSIoMesg g_adAudioSampleDmaMessages[GAME_AUDIO_DMA_MESSAGE_COUNT];
/** Music-sequence DMA completion queue.
 * @ghidraAddress USA: 0x80159be8
 */
extern OSMesgQueue g_sMusicSequenceDmaCompletionQueue;
/** Storage for shared DMA completion messages.
 * @ghidraAddress USA: 0x80159c08
 */
extern OSMesg g_apAudioDmaCompletionMessages[GAME_AUDIO_DMA_MESSAGE_COUNT];
/** Single music-sequence completion message slot.
 * @ghidraAddress USA: 0x80159f28
 */
extern OSMesg g_pMusicSequenceDmaCompletionMessage;
/** PI request reused for synchronous bank and sequence-directory reads.
 * @ghidraAddress USA: 0x80159f38
 */
extern OSIoMesg g_sAudioBankDmaMessage;
/** Alternating RSP audio task descriptors, allocated individually.
 * @ghidraAddress USA: 0x80159f70
 */
extern OSTask *g_apAudioTasks[GAME_AUDIO_TASK_COUNT];
/** Heap for synthesiser filters, voices, players, and event queues.
 * @ghidraAddress USA: 0x80159f78
 */
extern ALHeap g_sAudioSampleHeap;
/** Synthesiser registered as the libultra audio driver.
 * @ghidraAddress USA: 0x80159f88
 */
extern ALSynth g_sAudioSynthesizer;
/** Synthesiser configuration; unused fields retain their previous contents.
 * @ghidraAddress USA: 0x80159fd8
 */
extern ALSynConfig g_sAudioSynthConfig;
/** Compressed-sequence player configuration; diagnostic flags are not reset.
 * @ghidraAddress USA: 0x8015a008
 */
extern ALSeqpConfig g_sMusicSequencePlayerConfig;
/** Sound-player allocation limits and heap.
 * @ghidraAddress USA: 0x8015a028
 */
extern ALSndpConfig g_sSoundEffectPlayerConfig;
/** Start of the allocated RSP audio command buffer in eight-byte DMA words.
 * @ghidraAddress USA: 0x8015a038
 */
extern u64 *g_pAudioCommandBufferBase;
/** Three allocated stereo buffers, with interleaved signed sixteen-bit samples.
 * @ghidraAddress USA: 0x8015a048
 */
extern s16 *g_apAudioOutputBuffers[GAME_AUDIO_OUTPUT_BUFFER_COUNT];
/** Relocated sequence directory, allocated after reading its four-byte header.
 * @ghidraAddress USA: 0x8015b490
 */
extern ALSeqFile *g_pMusicSequenceFile;
/** Ceiling of outputRate / 60, rounded upwards to a sixteen-sample boundary.
 * @ghidraAddress USA: 0x8015b500
 */
extern s32 g_nAudioNominalFrameSampleCount;
/** Nominal frame sample count minus one synthesiser block.
 * @ghidraAddress USA: 0x8015b504
 */
extern s32 g_nAudioMinimumFrameSampleCount;
/** Compressed sequence DMA destination; the allocation is not cleared.
 * @ghidraAddress USA: 0x8015b50c
 */
extern u8 *g_pbMusicSequenceDmaBuffer;
/** Relocated melodic control file, including the trailing bank table.
 * @ghidraAddress USA: 0x8015b510
 */
extern ALBankFile *g_pMelodicCtl;
/** Relocated sound-effect control file, including the trailing bank table.
 * @ghidraAddress USA: 0x8015b514
 */
extern ALBankFile *g_pSfxCtl;
/** Preallocated compressed-sequence player storage.
 * @ghidraAddress USA: 0x80095d0c
 */
extern ALCSPlayer *g_pMusicSequencePlayer;
/** First bank from the melodic control file.
 * @ghidraAddress USA: 0x80095d14
 */
extern ALBank *g_pMelodicBank;
/** First bank from the sound-effect control file.
 * @ghidraAddress USA: 0x80095d1c
 */
extern ALBank *g_pSfxBank;
/** Custom effect parameter table, assigned even when effects are disabled.
 * @ghidraAddress USA: 0x80095df0
 */
extern s32 g_anAudioSynthEffectParameters[];
/** Single-precision duration of a nominal sixty-hertz audio frame in seconds.
 * @ghidraAddress USA: 0x8004bce8
 */
extern const f32 g_flAudioFrameDuration;
/** Sound-effect bank control ROM byte offset.
 * @ghidraAddress USA: 0x8004b658
 */
extern const u32 g_dwSoundEffectControlRomAddress;
/** Sound-effect bank control length in bytes.
 * @ghidraAddress USA: 0x8004b65c
 */
extern const u32 g_dwSoundEffectControlRomBytes;
/** Sound-effect wavetable sample ROM byte offset.
 * @ghidraAddress USA: 0x8004b660
 */
extern const u32 g_dwSoundEffectSampleRomAddress;
/** Melodic bank control ROM byte offset.
 * @ghidraAddress USA: 0x8004b668
 */
extern const u32 g_dwMusicControlRomAddress;
/** Melodic bank control length in bytes.
 * @ghidraAddress USA: 0x8004b66c
 */
extern const u32 g_dwMusicControlRomBytes;
/** Melodic wavetable sample ROM byte offset.
 * @ghidraAddress USA: 0x8004b670
 */
extern const u32 g_dwMusicSampleRomAddress;
/** Sequence directory and compressed sequence archive ROM byte offset.
 * @ghidraAddress USA: 0x8004b678
 */
extern const u32 g_dwSequenceArchiveRomAddress;
/** Configured music volume passed to SetMusicMasterVolume.
 * @ghidraAddress USA: 0x80167bf8
 */
extern s32 g_nConfiguredMusicVolume;

/**
 * Initialise the shared sample DMA cache and supply a voice's read callback.
 * @param state Writable pointer slot receiving the shared cache state address.
 * @return Sample DMA callback; the shared cache is allocated only on the first call.
 * @ghidraAddress USA: 0x80058738
 */
ALDmaProcedure *InitializeAudioSampleDmaCache(void *state);

/**
 * Allocate audio resources, DMA bank controls and the sequence directory, and initialise SDK
 * players. Call once after the main resource arena is available. DMA completion blocks; errors and
 * allocation failures are not checked. Existing sound-slot payloads are preserved while allocation
 * states reset.
 * @ghidraAddress USA: 0x80058890
 */
void InitializeGameAudioRuntime(void);

#endif
