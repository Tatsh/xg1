#ifndef XG1_N64_LIBULTRA_DRAFTS_AUDIO_ENVMIXER_H
#define XG1_N64_LIBULTRA_DRAFTS_AUDIO_ENVMIXER_H

#include "n64/libultra/include/audio.h"

/** Fixed-point envelope and RSP buffer limits. */
enum {
    ENVMIX_FRACTION_BITS = 16,       /*!< Fractional bits in a rate. */
    ENVMIX_GAIN_BITS = 15,           /*!< Fractional bits in a gain. */
    ENVMIX_GAIN_MINIMUM = 1,         /*!< Nonzero gain substituted after truncation. */
    ENVMIX_GAIN_MAXIMUM = 32767,     /*!< Maximum signed gain. */
    ENVMIX_FRACTION_MAXIMUM = 65535, /*!< Maximum fractional rate. */
    ENVMIX_RATE_STEPS = 32,          /*!< Maximum exponentiation iterations. */
    ENVMIX_RATE_BLOCK_SHIFT = 3,     /*!< Samples per rate step as a power of two. */
    ENVMIX_DMEM_LEFT = 0x440,        /*!< Main left output in RSP DMEM. */
    ENVMIX_DMEM_RIGHT = 0x580,       /*!< Main right output in RSP DMEM. */
    ENVMIX_DMEM_AUX_LEFT = 0x6c0,    /*!< Auxiliary left output in RSP DMEM. */
    ENVMIX_DMEM_AUX_RIGHT = 0x800,   /*!< Auxiliary right output in RSP DMEM. */
    ENVMIX_COMMAND = 3,              /*!< RSP envelope-mix opcode. */
    ENVMIX_VOLUME_COMMAND = 9,       /*!< RSP volume/rate opcode. */
    ENVMIX_AUX = 8,                  /*!< Auxiliary-buffer command flag. */
    ENVMIX_LEFT = 2,                 /*!< Left-channel volume flag. */
    ENVMIX_CURRENT_VOLUME = 4,       /*!< Current-volume command flag. */
    ENVMIX_LOG_BINS = 8,             /*!< Mantissa bins in the logarithm approximation. */
    ENVMIX_LOG_SCALE = 16,           /*!< Mantissa-to-bin multiplier. */
    ENVMIX_ROOT_SCALE = 0x40000000   /*!< Scale for the reciprocal sample count. */
};

/** Source-filter parameter for replacing the wave table. */
#define ENVMIX_SET_WAVETABLE 5

/** Equal-power Q15 gains, indexed by pan or effect mix in 0..127.
 * @ghidraAddress USA: 0x8009a7c8
 */
extern s16 g_asAudioEqualPowerTable[128];

/**
 * Split a finite double into a signed mantissa and a binary exponent by repeated scaling.
 * @param value Finite input, including zero.
 * @param exponent Writable exponent output; zero for a zero input.
 * @return Signed mantissa with magnitude in [0.5,1), or the original zero.
 * @ghidraAddress USA: 0x80086b08
 */
f64 ExtractDoubleMantissaExponent(f64 value, s32 *exponent);

/**
 * Mix a sample interval, applying queued voice controls whose timestamps fall within it.
 * Start controls initialise playback at their timestamp. Gain, pan, effect, stop, and forwarded
 * controls first mix preceding samples. Consumed updates return to the synthesiser free list.
 * Gains use squared Q15 volume and equal-power pan. Ramp changes preserve the current gain,
 * replacing a truncated zero with one. The final elapsed ramp count is capped at segmentEnd.
 * @param filter Writable complete ALEnvMixer with an initialised source and control list.
 * @param output Required by the filter interface; this routine uses its internal DMEM offset.
 * @param count Nonnegative sample count, with arithmetic fitting signed 32 bits.
 * @param sampleOffset Sample timestamp forwarded to source pulls.
 * @param commands Writable command buffer with sufficient space for every mixed segment.
 * @return First unused command entry.
 * @pre Control timestamps are ordered and not earlier than the interval start. Pan and effect
 * indices are in 0..127. Referenced wave tables and physical voices are valid. Ramp arithmetic
 * permits finite signed gain conversions. The global audio driver is initialised.
 * @ghidraAddress USA: 0x800871ec
 */
Acmd *alEnvmixerPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

#endif
