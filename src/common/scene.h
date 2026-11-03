#ifndef XG1_SCENE_H
#define XG1_SCENE_H

#include "ultratypes.h"

/* shortcut: only the list prefix is recovered, extend before allocating scene objects. */
typedef struct SceneObject {
    u8 unknown[12]; /* +0x00 */
    struct SceneObject *next;
} SceneObject;

/** @ghidraAddress USA: 0x8009fc40 */
void MoveSceneObjectSuccessors(SceneObject *source, SceneObject *destination);

#endif
