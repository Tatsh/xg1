#ifndef XG1_N64_LIBULTRA_AUDIO_RAW16_H
#define XG1_N64_LIBULTRA_AUDIO_RAW16_H

/**
 * @file
 * Pull routine of the sample load filter for uncompressed sixteen-bit waves.
 */

#include "n64/libultra/include/wavetable.h"

/**
 * Append raw sixteen-bit sample loads, loop copies, and end-of-wave clearing commands.
 * A zero sample count returns the original command cursor without reading the filter.
 * Align each DMA address down to eight bytes and load through the next eight-byte boundary.
 * Add the first DMA alignment offset to the returned DMEM output offset. Loop restarts
 * align intermediate destinations and move samples back to a contiguous output interval.
 * An initial nonzero loop count enables the whole pull; a finite count can decrement to
 * zero while the same pull continues across further loop boundaries. An all-clear pull
 * advances inputMemory without advancing sample. Other pulls advance both by requested
 * samples and their corresponding byte counts, after any loop restarts.
 * @param state Writable ALLoadFilter with raw wave metadata and an initialised DMA callback;
 * may be null when count is zero.
 * @param output Writable signed sixteen-bit DMEM byte offset, adjusted for the first DMA;
 * may be null when count is zero.
 * @param count Nonnegative requested sample count; byte counts fit signed 32-bit arithmetic.
 * @param sampleOffset Unused sample timestamp required by the filter interface.
 * @param commands Writable command storage sufficient for all loads, copies, and clearing.
 * @return First unused command entry, or commands when count is zero.
 * @pre Active loops have start less than end and sample at most end. Wave byte lengths
 * are nonnegative. Address and counter arithmetic fits 32 bits. DMA storage permits
 * eight-byte alignment and the extra load rounding. DMEM offsets and commands fit the
 * selected audio microcode buffers. Filter, wave, output, and commands do not overlap.
 * The DMA callback preserves valid filter and wave storage throughout the pull.
 * @ghidraAddress USA: 0x80086054
 */
Acmd *alRaw16Pull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

#endif
