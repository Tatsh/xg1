#ifndef XG1_N64_LIBULTRA_AUDIO_FXOUTPUT_H
#define XG1_N64_LIBULTRA_AUDIO_FXOUTPUT_H

/**
 * @file
 * Output-tap loader of an effect delay section, with optional chorus resampling.
 */

#include "n64/libultra/include/audio.h"

/**
 * Load an effect section's output delay and append optional chorus resampling.
 * Without a resampler, load the output tap directly. Otherwise advance triangle modulation,
 * divide by the pre-call signed delay span, quantise to signed Q15, and form a float pitch
 * ratio through double-precision subtraction from one. Accumulate fractional input demand,
 * truncate consumed samples, and retain the fraction. Align the source down to eight bytes,
 * load scratch DMEM at byte 640, and resample into the requested destination. Clear the current
 * resampler's first-use flags and advance cumulative delay deviation by consumed minus requested.
 * @param effect Writable effect with a valid delay-ring input cursor and storage.
 * @param section Writable section with optional resampler state and finite modulation fields.
 * @param destinationDmem Output DMEM byte offset, encoded in sixteen bits.
 * @param count Requested output sample count; the encoded byte count is twice the sample count.
 * @param commands Writable audio command cursor with room for the load and two extra packets.
 * @return Cursor after the load and optional buffer-selection/resample packets.
 * @pre Delay addresses satisfy the loader's single-wrap requirements. With resampling, the delay
 * span is nonzero and representable as s32; pitch and sample-demand conversions fit s32. State
 * and command allocations do not overlap. Helpers preserve valid current effect/section pointers.
 * Tap arithmetic follows the N64's 32-bit sample-pointer representation. No RSP samples execute
 * here.
 * @ghidraAddress USA: 0x80088024
 */
Acmd *
_loadOutputBuffer(ALFx *effect, ALDelay *section, s32 destinationDmem, s32 count, Acmd *commands);

#endif
