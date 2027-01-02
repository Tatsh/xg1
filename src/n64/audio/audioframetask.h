#ifndef XG1_N64_AUDIOFRAMETASK_H
#define XG1_N64_AUDIOFRAMETASK_H

/**
 * @file
 * State of the audio frame task builder, the RSP microcode symbols, and the routine that builds
 * the next audio task.
 */

#include "n64/audio/audioinit.h"

/** Signed stereo frame counts for the three rotating output buffers.
 * @ghidraAddress USA: 0x80095cf8
 */
extern s16 g_anAudioOutputSampleCounts[GAME_AUDIO_OUTPUT_BUFFER_COUNT];

/** Alternating task-descriptor selector, zero or one; command storage is shared.
 * @ghidraAddress USA: 0x80095d04
 */
extern s32 g_nAudioTaskIndex;

/** Signed frame counter; its remainder modulo three selects an output buffer.
 * @ghidraAddress USA: 0x80095d08
 */
extern s32 g_nAudioFrameIndex;

/** Nonzero permits submission of the prepared task; set before command generation.
 * @ghidraAddress USA: 0x80095d20
 */
extern s32 g_nAudioTaskFramePending;

/** AI length captured by submission, in stereo sample frames rather than bytes.
 * @ghidraAddress USA: 0x80095ef8
 */
extern s32 g_nAudioQueuedSampleCount;

/** Shared command cursor, reset to the buffer base and replaced by alAudioFrame's result.
 * @ghidraAddress USA: 0x8015b494
 */
extern Acmd *g_pAudioCommandWriteCursor;

/** Selected task descriptor; reloaded after synthesis before its fields are written.
 * @ghidraAddress USA: 0x8015b498
 */
extern OSTask *g_pCurrentAudioTask;

/** Physical address of the selected interleaved stereo buffer, passed to synthesis.
 * @ghidraAddress USA: 0x8015b508
 */
extern s16 *g_pAudioPhysicalOutputSampleBuffer;

/** RSP boot microcode.
 * @ghidraAddress USA: 0x80077830
 */
extern u64 g_adRspBootMicrocode[];

/** End of the RSP boot microcode, the address where the default graphics text begins.
 * @ghidraAddress USA: 0x80077900
 */
extern u64 g_adRspBootMicrocodeEnd[];

/** Default graphics microcode text, immediately after the boot microcode.
 * @ghidraAddress USA: 0x80077900
 */
extern u64 g_adRspDefaultGraphicsTextMicrocode[];

/** Audio microcode text supplied to the audio task.
 * @ghidraAddress USA: 0x80076a10
 */
extern u64 g_adRspAudioTextMicrocode[];

/** Audio microcode data; its end is the default graphics-data symbol.
 * @ghidraAddress USA: 0x80097af8
 */
extern u64 g_adRspAudioDataMicrocode[];

/** Default graphics microcode data, immediately after audio microcode data.
 * @ghidraAddress USA: 0x80097db8
 */
extern u64 g_adRspDefaultGraphicsDataMicrocode[];

/**
 * Generate an audio command list and initialise the selected RSP audio task.
 * Reset the command cursor, select one of two task descriptors, and mark a frame pending.
 * Select the output buffer by the signed frame counter remainder modulo three. Convert
 * its address to physical before reading nominal, queued, and minimum sample counts.
 * Compute ((nominal - queued + 40) & -16) + 16, narrow to signed sixteen bits,
 * compare against the signed minimum, and narrow the minimum on replacement.
 * Add sixteen frames when output plus four times the count is exactly 8 KiB aligned.
 * Synthesis returns the command end; an end beyond the current base plus 12000 bytes
 * enters the platform debugger. If resumed, descriptor generation continues.
 * Write task type, flags, microcode pointers and lengths, and command pointer and length.
 * Other task fields retain their previous values. Update music, then sound effects.
 * @pre Task index is zero or one. Frame counter is nonnegative. Selected descriptors,
 * buffers, command allocation, synthesiser, and player services are initialised. Sample
 * arithmetic fits signed 32 bits. Output allocation has room for the final stereo count.
 * Command end and base refer to the same allocation, with an eight-byte element stride.
 * Calls are serial with task submission and other audio-state updates.
 * @ghidraAddress USA: 0x80058f58
 */
void BuildNextAudioFrameTask(void);

#endif
