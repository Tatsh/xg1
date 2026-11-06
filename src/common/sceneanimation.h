#ifndef XG1_SCENEANIMATION_H
#define XG1_SCENEANIMATION_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x800f1fd4 */
void LoadMenuSceneAnimation(u32 resourceIndex);

typedef struct SceneAnimationState SceneAnimationState;
typedef struct SceneAnimationData SceneAnimationData;

/** @ghidraAddress USA: 0x800fb9f0 */
void UpdateScheduledSceneAnimationSequences(void);

/* shortcut: fixed header only, extend before allocating, copying, or traversing slots. */
struct SceneAnimationState {
    SceneAnimationData *data;
    u32 frame;
    f32 frameFraction;
    u32 frameCount;
    u32 objectCount;
};

enum { SCENE_ANIMATION_REBUILD_SLOTS = 1 };

/** @ghidraAddress USA: 0x800f669c */
void AdvanceSceneAnimationState(SceneAnimationState *state, f32 frames);

/** @ghidraAddress USA: 0x800f6558 */
void SeekSceneAnimationFrame(SceneAnimationState *state, s32 frame, s32 rebuildSlots);

/** @ghidraAddress USA: 0x800f20b0 */
void UpdateStandaloneSceneAnimationPlayback(void);

/** @ghidraAddress USA: 0x800f2148 */
void RenderStandaloneSceneAnimationPlayback(void);

/** @ghidraAddress USA: 0x8010d370 */
extern s32 g_nStandaloneAnimationTickDivider;

typedef void (*SceneAnimationBackgroundRenderer)(s32 red, s32 green, s32 blue);

/** @ghidraAddress USA: 0x8010dbd0 */
extern SceneAnimationBackgroundRenderer g_pSceneAnimationBackgroundRenderer;

/** @ghidraAddress USA: 0x8017abfa */
extern u16 g_wStandaloneSceneAnimationStateHandle;

/** @ghidraAddress USA: 0x8017abfc */
extern u16 g_wStandaloneSceneAnimationDataHandle;

/** @ghidraAddress USA: 0x800f7408 */
void ReleaseSceneAnimationSlotKinds(SceneAnimationState *state);

/** @ghidraAddress USA: 0x800f7254 */
void UpdateAndDrawSceneAnimationSlots(SceneAnimationState *state);

/** @ghidraAddress USA: 0x800f2058 */
void StopStandaloneSceneAnimationPlayback(void);

/** @ghidraAddress USA: 0x800f8a50 */
void PlaySceneAnimationSoundEvent(s32 identifier, void *animation, u32 parameter, u32 sound);

#endif
