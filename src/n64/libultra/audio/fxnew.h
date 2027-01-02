#ifndef XG1_N64_LIBULTRA_AUDIO_FXNEW_H
#define XG1_N64_LIBULTRA_AUDIO_FXNEW_H

/**
 * @file
 * Built-in parameter streams that alFxNew reads for the SDK effect presets.
 */

#include "n64/libultra/include/audioinit.h"

/**
 * Three-section room parameters, including a 4000-sample shared buffer and final low-pass stage.
 * @ghidraAddress USA: 0x8009a638
 */
extern s32 g_anAlFxSmallRoomParameters[26];
/**
 * Four-section room parameters with a 4000-sample shared buffer and final low-pass stage.
 * @ghidraAddress USA: 0x8009a6a0
 */
extern s32 g_anAlFxBigRoomParameters[34];
/**
 * Single feedback-delay echo parameters with an 8000-sample shared buffer.
 * @ghidraAddress USA: 0x8009a728
 */
extern s32 g_anAlFxEchoParameters[10];
/**
 * Single modulated-delay chorus parameters with an 800-sample shared buffer.
 * @ghidraAddress USA: 0x8009a750
 */
extern s32 g_anAlFxChorusParameters[10];
/**
 * Single modulated-delay flange parameters with an 800-sample shared buffer.
 * @ghidraAddress USA: 0x8009a778
 */
extern s32 g_anAlFxFlangeParameters[10];
/**
 * Empty default parameter stream with zero sections, zero buffer length, and eight zero words.
 * @ghidraAddress USA: 0x8009a7a0
 */
extern s32 g_anAlFxNullParameters[10];

#endif
