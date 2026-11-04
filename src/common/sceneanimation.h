#ifndef XG1_SCENEANIMATION_H
#define XG1_SCENEANIMATION_H

#include "ultratypes.h"

typedef struct SceneAnimationState SceneAnimationState;

typedef void (*SceneAnimationBackgroundRenderer)(s32 red, s32 green, s32 blue);

/** @ghidraAddress USA: 0x8010dbd0 */
extern SceneAnimationBackgroundRenderer g_pSceneAnimationBackgroundRenderer;

/** @ghidraAddress USA: 0x8017abfa */
extern u16 g_wStandaloneSceneAnimationStateHandle;

/** @ghidraAddress USA: 0x8017abfc */
extern u16 g_wStandaloneSceneAnimationDataHandle;

/** @ghidraAddress USA: 0x800f7408 */
void ReleaseSceneAnimationSlotKinds(SceneAnimationState *state);

/** @ghidraAddress USA: 0x800f2058 */
void StopStandaloneSceneAnimationPlayback(void);

/** @ghidraAddress USA: 0x800f8a50 */
void PlaySceneAnimationSoundEvent(s32 identifier, void *animation, u32 parameter, u32 sound);

#endif
