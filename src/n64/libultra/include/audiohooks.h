#ifndef XG1_N64_LIBULTRA_AUDIOHOOKS_H
#define XG1_N64_LIBULTRA_AUDIOHOOKS_H

/** Return without side effects before audio bank patching; source name is provisional.
 * @ghidraAddress USA: 0x80080010
 */
void SkipFirstAudioBankPatchHook(void);

/** Return without side effects before audio bank patching; source name is provisional.
 * @ghidraAddress USA: 0x80080018
 */
void SkipSecondAudioBankPatchHook(void);

/** Return without side effects before audio bank construction; source name is provisional.
 * @ghidraAddress USA: 0x8008010c
 */
void SkipAudioBankConstructionHook(void);

/** Return without side effects before compressed sequence decoding; source name is provisional.
 * @ghidraAddress USA: 0x800805bc
 */
void SkipCompressedSequenceDecodeHook(void);

/** Return without side effects before compressed sequence event logic; name is provisional.
 * @ghidraAddress USA: 0x80081404
 */
void SkipCompressedSequenceMetaHook(void);

/** Return without side effects before compressed voice events; source name is provisional.
 * @ghidraAddress USA: 0x80081e04
 */
void SkipCompressedVoiceEventHook(void);

/** Return without side effects before voice sequence delta logic; name is provisional.
 * @ghidraAddress USA: 0x80082778
 */
void SkipSequenceDeltaHook(void);

/** Return without side effects before standard voice events; source name is provisional.
 * @ghidraAddress USA: 0x80083604
 */
void SkipStandardVoiceEventHook(void);

/** Return without side effects before MIDI byte decoding; source name is provisional.
 * @ghidraAddress USA: 0x80083f70
 */
void SkipMidiByteReaderHook(void);

#endif
