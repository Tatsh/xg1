#ifndef XG1_N64_LIBULTRA_AUDIOHOOKS_H
#define XG1_N64_LIBULTRA_AUDIOHOOKS_H

/** Return without side effects before voice sequence delta logic; name is provisional.
 * @ghidraAddress USA: 0x80082778
 */
void SkipSequenceDeltaHook(void);

/** Return without side effects before standard voice events; source name is provisional.
 * @ghidraAddress USA: 0x80083604
 */
void SkipStandardVoiceEventHook(void);

#endif
