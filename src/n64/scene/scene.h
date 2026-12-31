#ifndef XG1_SCENE_H
#define XG1_SCENE_H

#include "n64/race/camera.h"

typedef struct SceneObject SceneObject;

/** @ghidraAddress USA: 0x80095694 */
extern s32 g_nSimulationTick;

typedef void SceneObjectUpdate(SceneObject *object, SceneObject *previous);
typedef void
SceneObjectRender(const RacerCameraState *camera, SceneObject *object, s32 bufferIndex);

/* shortcut: only the list prefix is recovered, extend before allocating scene objects. */
struct SceneObject {
    SceneObjectUpdate *update;
    SceneObjectRender *render;
    u8 unknown[4]; /* +0x08 */
    SceneObject *next;
};

/** @ghidraAddress USA: 0x801833a8 */
extern SceneObject *g_pSceneObjectListRoot;

/** @ghidraAddress USA: 0x80106410 */
extern s32 g_nSceneObjectDetachedAllocation;

/** @ghidraAddress USA: 0x80106414 */
extern SceneObject *g_pLastAllocatedSceneObject;

/** @ghidraAddress USA: 0x8009f630 */
void UpdateSceneObjectList(void);

/** @ghidraAddress USA: 0x8009fc40 */
void MoveSceneObjectSuccessors(SceneObject *source, SceneObject *destination);

#endif
