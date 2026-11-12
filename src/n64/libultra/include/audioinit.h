#ifndef XG1_N64_LIBULTRA_AUDIOINIT_H
#define XG1_N64_LIBULTRA_AUDIOINIT_H

#include "audio.h"
#include "cache.h"

/** Fixed resources selected by this SDK synthesiser constructor. */
enum {
    AL_SYNTH_MAX_OUTPUT_SAMPLES = 160, /*!< Maximum samples generated per RSP synthesis block. */
    AL_SYNTH_AUX_BUS_COUNT = 1         /*!< One auxiliary voice bus, regardless of maxFXBusses. */
};

/** Fixed sound-player heartbeat period in microseconds. */
enum { AL_SNDP_FRAME_MICROSECONDS = 16000 };

/** Synthesiser resources and output format; the N64 layout occupies 36 bytes. */
struct ALSynConfig {
    s32 maxVVoices;  /*!< Maximum virtual voices; unused by this synthesiser version. */
    s32 maxPVoices;  /*!< Number of physical voices allocated from heap. */
    s32 maxUpdates;  /*!< Number of pending synthesiser parameter updates allocated. */
    s32 maxFXBusses; /*!< Requested effect buses; this version always creates one auxiliary bus. */
    ALDmaFactory *dmaproc; /*!< Factory for each physical voice's sample DMA callback. */
    ALHeap *heap;   /*!< Initialised heap with sufficient storage for all requested resources. */
    s32 outputRate; /*!< Actual hardware output frequency in samples per second. */
    u8 fxType;      /*!< Effect selector; zero bypasses the effect filter. */
    s32 *params;    /*!< Custom effect parameters, used only for a custom effect selector. */
};

/** Sequence-player resource limits and optional vibrato/tremolo callbacks, occupying 28 bytes. */
typedef struct {
    s32 maxVoices;  /*!< Maximum simultaneous sequence voices allocated from heap. */
    s32 maxEvents;  /*!< Number of pending sequence events allocated from heap. */
    u8 maxChannels; /*!< MIDI channel count; channel storage uses sixteen bytes per channel. */
    u8 debugFlags;  /*!< SDK diagnostic flags; unused by this release constructor. */
    ALHeap *heap;   /*!< Initialised audio heap with sufficient storage for requested resources. */
    ALSequenceOscillatorInit
        *initOsc; /*!< Oscillator initialiser, or null to disable oscillators. */
    ALSequenceOscillatorUpdate *updateOsc; /*!< Update callback paired with initOsc, or null. */
    ALSequenceOscillatorStop *stopOsc;     /*!< Release callback paired with initOsc, or null. */
} ALSeqpConfig;

/** Sound-player resource limits, occupying twelve bytes on N64. */
typedef struct {
    s32 maxSounds; /*!< Maximum simultaneous allocated sounds. */
    s32 maxEvents; /*!< Number of pending sound events allocated from heap. */
    ALHeap *heap;  /*!< Initialised audio heap with sufficient storage for requested resources. */
} ALSndpConfig;

/** Bank-file header followed by bankCount bank pointers; pointer offsets require relocation. */
typedef struct {
    s16 revision;     /*!< Bank format revision from the control file. */
    s16 bankCount;    /*!< Number of trailing bank pointers. */
    ALBank *banks[1]; /*!< Variable-length bank table beginning four bytes after the header. */
} ALBankFile;

/** Bank relocation constants used by this SDK. */
enum {
    AL_BANK_FILE_REVISION = 0x4231, /*!< Revision accepted by alBnkfNew. */
    AL_BANK_POINTERS_PATCHED = 1    /*!< Bank, instrument, sound, or wave already relocated. */
};

/**
 * Relocate an instrument's sound and sample pointers within a bank file.
 * @param instrument Instrument whose pointers are stored as file offsets.
 * @param bankBase Start of the loaded control file.
 * @param unused Unused argument slot in the ROM calling convention.
 * @param sampleRomAddress ROM byte offset of the associated sample table.
 * @ghidraAddress USA: 0x80080020
 */
void _bnkfPatchInst(ALInstrument *instrument, u8 *bankBase, s32 unused, u32 sampleRomAddress);

/**
 * Allocate a compressed MIDI player's channels, voices, and event queue, then register its handler.
 * @param player Writable player storage, valid for the lifetime of synthesiser registration.
 * @param config Resource limits and initialised heap; allocation failure is not handled.
 * @ghidraAddress USA: 0x80082420
 */
void alCSPNew(ALCSPlayer *player, ALSeqpConfig *config);

/**
 * Allocate a standard MIDI player's channels, voices, and event queue, then register its handler.
 * @param player Writable player storage, valid for the lifetime of synthesiser registration.
 * @param config Resource limits and initialised heap; allocation failure is not handled.
 * @ghidraAddress USA: 0x80083da4
 */
void alSeqpNew(ALSeqPlayer *player, ALSeqpConfig *config);

/**
 * Allocate sound states and an event queue, then register the sound player with the synthesiser.
 * @param player Writable player storage, valid for the lifetime of synthesiser registration.
 * @param config Resource limits and initialised heap; allocation failure is not handled.
 * @stub Register allocation and stack layout remain unmatched.
 * @ghidraAddress USA: 0x80084b24
 */
void alSndpNew(ALSndPlayer *player, ALSndpConfig *config);

/**
 * Relocate bank control pointers in place and add the sample ROM base to wavetable addresses.
 * @param file Writable complete bank control file with AL_BANK_FILE_REVISION. Other revisions are
 * ignored; previously relocated banks are skipped.
 * @param sampleRomAddress ROM byte offset of the associated sample table.
 * @ghidraAddress USA: 0x80080114
 */
void alBnkfNew(ALBankFile *file, u32 sampleRomAddress);

/**
 * Configure AI divisors using the video clock and requested frequency.
 * @param frequency Requested frequency in hertz; unsupported divisors fail.
 * @return Actual output frequency in hertz, or -1 for an unsupported divisor.
 * @pre frequency is nonzero; the original routine divides by the requested value.
 * @ghidraAddress USA: 0x80088f30
 */
s32 osAiSetFrequency(u32 frequency);

#endif
