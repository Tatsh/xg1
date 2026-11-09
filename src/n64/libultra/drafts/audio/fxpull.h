#ifndef XG1_N64_LIBULTRA_DRAFTS_AUDIO_FXPULL_H
#define XG1_N64_LIBULTRA_DRAFTS_AUDIO_FXPULL_H

#include "n64/libultra/include/audio.h"

/** Scratch buffer offsets and Q15 coefficients used by the effect downmix. */
enum {
    FX_PULL_INPUT_BUFFER = 0,      /*!< First 320-byte delay-section scratch buffer. */
    FX_PULL_OUTPUT_BUFFER = 320,   /*!< Second 320-byte delay-section scratch buffer. */
    FX_PULL_SELF_MIX_GAIN = -9597, /*!< Added self-gain reduces left input to about 0.7071. */
    FX_PULL_OTHER_MIX_GAIN = 23170 /*!< Right input contribution, about 0.7071 in Q15. */
};

/** Append DMEM-to-ring transfer commands, splitting a transfer at the ring endpoint.
 * @param effect Valid effect with readable ring base and sample length.
 * @param destination Ring destination expressed as a signed sixteen-bit sample pointer.
 * @param sourceDmem Source DMEM byte offset.
 * @param count Number of sixteen-bit samples to transfer.
 * @param commands Writable command cursor with sufficient packet storage.
 * @return Cursor following the appended commands.
 * @pre Count and destination meet the effect ring's single-wrap transfer requirements.
 * @ghidraAddress USA: 0x80087d10
 */
Acmd *AppendEffectDelaySaveCommands(
    ALFx *effect, s16 *destination, s32 sourceDmem, s32 count, Acmd *commands);
/** Append ring-to-DMEM transfer commands with delay-address wrapping.
 * @param effect Valid effect with readable ring base and sample length.
 * @param source Delay source expressed as a signed sixteen-bit sample pointer.
 * @param destinationDmem Destination DMEM byte offset.
 * @param count Number of sixteen-bit samples to transfer.
 * @param commands Writable command cursor with sufficient packet storage.
 * @return Cursor following the appended commands.
 * @pre Count and source meet the effect ring's single-wrap transfer requirements.
 * @ghidraAddress USA: 0x80087e98
 */
Acmd *AppendEffectDelayLoadCommands(
    ALFx *effect, s16 *source, s32 destinationDmem, s32 count, Acmd *commands);
/** Append output-delay loading and optional resampling for one effect section.
 * @param effect Valid effect ring and current input cursor.
 * @param section Writable delay section with valid optional resampler state.
 * @param destinationDmem Destination DMEM byte offset.
 * @param count Number of output samples requested.
 * @param commands Writable command cursor with sufficient packet storage.
 * @return Cursor following the appended commands.
 * @pre Delay addresses and optional modulation state satisfy the original loader's bounds.
 * @ghidraAddress USA: 0x80088024
 */
Acmd *AppendModulatedEffectDelayCommands(
    ALFx *effect, ALDelay *section, s32 destinationDmem, s32 count, Acmd *commands);

#endif
