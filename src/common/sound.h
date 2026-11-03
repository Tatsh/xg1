#ifndef XG1_SOUND_H
#define XG1_SOUND_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80095d28 */
extern s32 g_nMusicVolumeScale;

/** @ghidraAddress USA: 0x80095d3c */
extern s32 g_nMusicVolumeRefreshRequested;

/** @ghidraAddress USA: 0x80095d40 */
extern s32 g_nGeneralSoundEffectVolumeScale;

/** @ghidraAddress USA: 0x80095d44 */
extern s32 g_nSoundEffectVolumeRefreshRequested;

/** @ghidraAddress USA: 0x80095d48 */
extern s32 g_nStopAllSoundEffects;

/** @ghidraAddress USA: 0x80059884 */
void RequestStopAllSoundEffects(void);

/** @ghidraAddress USA: 0x800591fc */
void SetMusicMasterVolume(s32 volume);

/** @ghidraAddress USA: 0x80059868 */
void SetGeneralSoundEffectVolumeScale(s32 volume);

#endif
