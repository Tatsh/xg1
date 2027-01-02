#ifndef XG1_N64_LIBULTRA_AUDIO_LOADPARAM_H
#define XG1_N64_LIBULTRA_AUDIO_LOADPARAM_H

/**
 * @file
 * Parameter handler that installs a wave in the sample load filter or resets its playback.
 */

#include "n64/libultra/include/wavetable.h"

/** Load-filter parameter selector for installing encoded or raw sample metadata. */
enum {
    AL_FILTER_SET_WAVETABLE = 5 /*!< Install value as the filter's writable ALWaveTable. */
};

/**
 * Install a sample wave or reset the load filter's playback position.
 * AL_FILTER_SET_WAVETABLE installs value, resets sample to zero, and copies the wave base
 * into inputMemory. ADPCM installation truncates the wave byte length to complete nine-byte
 * frames, selects alAdpcmPull, derives the predictor-book byte size, and copies loop history
 * when supplied. Raw sixteen-bit installation selects alRaw16Pull and copies loop metadata.
 * Either recognised format without a loop clears start, end, and count. Other formats only
 * replace the wave, input address, and sample position; other filter members are untouched.
 * AL_FILTER_RESET clears lastSample and sample and sets first to A_INIT. A supplied wave
 * restores its base address and its loop count when the recognised format has a loop.
 * Reset without a wave preserves inputMemory. Reset without a loop preserves loop metadata.
 * Wave installation preserves first and lastSample. Other selectors have no effect.
 * @param filter Writable ALLoadFilter for installation or reset; unused for other selectors.
 * @param parameter AL_FILTER_SET_WAVETABLE, AL_FILTER_RESET, or an ignored selector.
 * @param value Writable ALWaveTable for installation; ignored for other selectors.
 * @return Unspecified. Callers must discard the result required by the filter callback type.
 * @pre ADPCM waves have valid predictor books. Optional loop pointers address complete loop
 * records, and loopState permits an ADPCM_STATE copy when an ADPCM loop is installed.
 * Predictor size arithmetic fits signed 32 bits. Filter, wave, book, loop, and loop-state
 * storage do not overlap. Wave descriptors remain valid throughout the call.
 * @ghidraAddress USA: 0x80085e80
 */
s32 alLoadParam(void *filter, s32 parameter, void *value);

#endif
