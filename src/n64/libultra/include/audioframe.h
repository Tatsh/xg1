#ifndef XG1_N64_LIBULTRA_AUDIOFRAME_H
#define XG1_N64_LIBULTRA_AUDIOFRAME_H

/**
 * @file
 * The SDK synthesiser routine that services audio players and builds the RSP commands of one
 * output frame.
 */

#include "n64/libultra/include/audio.h"

/** Build RSP commands for an interleaved stereo output frame.
 * Service players in ascending signed sample distance from the current synthesiser time;
 * ties select the first linked player. Call a player while its distance is less than sampleCount.
 * Align each parameter timestamp down to sixteen samples before calling its handler. Convert
 * returned microseconds and output rate to float, multiply in float, divide by one million in
 * double precision, add one half, narrow to float, and truncate to a signed sample increment.
 * Callback and current sample timestamps wrap at 32 bits. Generate blocks of at most the current
 * maxOutputSamples, setting the output filter's destination before pulling each block. Each
 * block starts with a segment-zero command. Advance output by two halfwords per sample frame.
 * With no players, write commandCount zero and return commands without collecting voices.
 * Otherwise, even a nonpositive sampleCount updates the aligned parameter timestamp, writes
 * commandCount, and collects pending physical voices before returning the command cursor.
 * @param commands Writable aligned command storage with capacity for every filter command.
 * @param commandCount Writable command count, in eight-byte Acmd entries.
 * @param output Writable interleaved stereo buffer for sampleCount frames when positive.
 * @param sampleCount Signed number of stereo sample frames requested.
 * @return Command cursor immediately after the generated packets.
 * @pre g_pAudioDriver refers to a complete initialised synthesiser. Player lists are acyclic;
 * each scheduler search has a player whose signed distance is less than INT_MAX. Handlers
 * preserve valid lists and filters and advance scheduling enough for the callback loop to end.
 * Floating-point interval arithmetic is finite and its truncated result fits signed 32 bits.
 * Every generated block has positive maxOutputSamples. Filter handlers preserve valid buffers
 * and return a cursor in the command allocation. No storage or capacity error is reported.
 * @ghidraAddress USA: 0x80085148
 */
Acmd *alAudioFrame(Acmd *commands, s32 *commandCount, s16 *output, s32 sampleCount);

#endif
