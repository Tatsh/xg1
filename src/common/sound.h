#ifndef XG1_SOUND_H
#define XG1_SOUND_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80095d48 */
extern s32 g_nStopAllSoundEffects;

/** @ghidraAddress USA: 0x80059884 */
void RequestStopAllSoundEffects(void);

#endif
