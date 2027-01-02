#ifndef XG1_N64_LIBULTRA_INCLUDE_FXPARAMHDL_H
#define XG1_N64_LIBULTRA_INCLUDE_FXPARAMHDL_H

/**
 * @file
 * Parameter numbering and conversion constants of the SDK handler that sets the delay-section
 * controls of an audio effect.
 */

#include "n64/libultra/include/audio.h"

/** Encoding of a section number and its control in an effect parameter number. */
enum {
    AL_FX_SECTION_PARAMETER_BASE = 2,  /*!< Skip the section-count and ring-length parameters. */
    AL_FX_SECTION_PARAMETER_COUNT = 8, /*!< Controls encoded for each delay section. */
    AL_FX_DELAY_INPUT = 0,       /*!< Input delay, rounded down to a multiple of eight samples. */
    AL_FX_DELAY_OUTPUT = 1,      /*!< Output delay, rounded down to a multiple of eight samples. */
    AL_FX_DELAY_FEEDBACK = 2,    /*!< Low signed halfword becomes the feedback coefficient. */
    AL_FX_DELAY_FEEDFORWARD = 3, /*!< Low signed halfword becomes the feedforward coefficient. */
    AL_FX_DELAY_GAIN = 4,        /*!< Low signed halfword becomes the output gain. */
    AL_FX_DELAY_MODULATION_RATE = 5,  /*!< Rate control divided by 1000 before phase scaling. */
    AL_FX_DELAY_MODULATION_DEPTH = 6, /*!< Depth in hundredths of a cent. */
    AL_FX_DELAY_LOWPASS_CUTOFF = 7,  /*!< Cutoff coefficient, applied only to an existing filter. */
    AL_FX_DELAY_SAMPLE_ALIGNMENT = 8 /*!< Delay positions are aligned to eight-sample blocks. */
};

/** Divisor for the integer modulation-rate control; division rounds to single precision. */
#define AL_FX_PARAMETER_RATE_DIVISOR 1000.0f
/** Triangle phase scale applied to the converted rate before division by the output rate. */
#define AL_FX_PARAMETER_PHASE_RANGE 2.0
/** Original double divisor converting hundredths of a cent to a fraction of delay-span length.
 * The value is 120000 divided by the natural logarithm of two.
 * @ghidraAddress USA: 0x8004cf88
 */
#define AL_FX_PARAMETER_CENTS_DIVISOR 173123.404906676

/** Original readonly double underlying AL_FX_PARAMETER_CENTS_DIVISOR.
 * @ghidraAddress USA: 0x8004cf88
 */
extern const f64 g_dEffectParameterModulationDepthDivisor;

#endif
