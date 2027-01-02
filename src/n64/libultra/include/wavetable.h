#ifndef XG1_N64_LIBULTRA_WAVETABLE_H
#define XG1_N64_LIBULTRA_WAVETABLE_H

/**
 * @file
 * SDK wave-table records with their ADPCM and raw sample formats, and the ADPCM filter routine
 * that builds decode commands for a voice.
 */

#include "n64/libultra/include/audio.h"

/** ADPCM predictor coefficients; storage extends by order times predictorCount times eight shorts.
 * The first eight bytes precede the variable-length coefficient array.
 */
typedef struct {
    s32 order;           /*!< Number of previous samples used per predictor. */
    s32 predictorCount;  /*!< Number of predictors selected by encoded frame headers. */
    s16 coefficients[1]; /*!< First coefficient; allocation must cover every predictor. */
} ALADPCMBook;

/** ADPCM loop interval and the decoder history restored at a loop restart. */
typedef struct {
    u32 start;         /*!< First sample in the loop, inclusive. */
    u32 end;           /*!< Final sample boundary, exclusive. */
    u32 count;         /*!< Remaining restarts, with all bits set for unlimited looping. */
    ADPCM_STATE state; /*!< Decoder history preceding the restart frame. */
} ALADPCMloop;

/** Encoded wave formats accepted by the load-filter parameter handler. */
enum {
    AL_WAVE_ADPCM = 0, /*!< Nine encoded bytes per sixteen decoded samples. */
    AL_WAVE_RAW16 = 1  /*!< Uncompressed signed sixteen-bit samples. */
};

/** Format-dependent wave references selected by ALWaveTable::type. */
typedef union {
    struct {
        ALADPCMloop *loop; /*!< Optional ADPCM loop and initial decoder history. */
        ALADPCMBook *book; /*!< Required predictor book for ADPCM decoding. */
    } adpcm;               /*!< ADPCM decoding metadata. */
    struct {
        ALRawLoop *loop; /*!< Optional raw-sample loop interval. */
    } raw;               /*!< Raw sixteen-bit sample metadata. */
} ALWaveInfo;

/** Complete twenty-byte N64 wave descriptor, with natural alignment before waveInfo. */
struct ALWaveTable {
    u8 *base;   /*!< Encoded sample address passed to the DMA callback. */
    s32 length; /*!< Encoded byte length, rounded down to complete ADPCM frames when installed. */
    u8 type;    /*!< AL_WAVE_ADPCM or AL_WAVE_RAW16. */
    u8 flags;   /*!< Bank relocation flags used when resolving wave references. */
    ALWaveInfo waveInfo; /*!< Metadata for the selected wave format. */
};

/** Append ADPCM decoding commands, restarting loops or clearing samples beyond the wave end.
 * A zero count returns the original command cursor without accessing wave metadata. Nonzero
 * pulls first load the predictor book. Cached frame samples can avoid DMA. The returned DMEM
 * offset skips decoder history, and loop segments are moved into a contiguous output interval.
 * Finite loop counts decrement at restarts; all bits set selects unlimited restarts.
 * @param filter Writable ALLoadFilter with valid ADPCM state, wave metadata, and DMA callback.
 * @param output Writable signed sixteen-bit RSP DMEM byte offset, updated after the first decode.
 * @param count Nonnegative requested sample count; arithmetic must fit signed 32 bits.
 * @param sampleOffset Unused sample timestamp required by the filter interface.
 * @param commands Writable command buffer with room for every decode, restart, move, and clear.
 * @return First unused command entry.
 * @pre Loop end exceeds loop start, and the current sample does not exceed an active loop end.
 * Frame sample offsets are in 0..15. DMA storage permits eight-byte alignment and the extra
 * eight-byte load rounding. Wave, history, command, and output storage do not overlap.
 * The selected RSP audio microcode and DMEM buffers are initialised by the caller.
 * @ghidraAddress USA: 0x8008652c
 */
Acmd *alAdpcmPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

#endif
