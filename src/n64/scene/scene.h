#ifndef XG1_SCENE_H
#define XG1_SCENE_H

/**
 * @file
 * Scene object list linkage, its callbacks, the simulation tick, and the list update.
 */

#include "n64/race/camera.h"

/** Scene object list node. */
typedef struct SceneObject SceneObject;

/**
 * Simulation tick, incremented by the race worker and copied from the menu worker frame counter
 * in front-end presentations.
 * @ghidraAddress USA: 0x80095694
 */
extern s32 g_nSimulationTick;

/**
 * Per-frame update callback of a scene object.
 * @param object The object being updated.
 * @param previous The list predecessor of the object.
 */
typedef void SceneObjectUpdate(SceneObject *object, SceneObject *previous);
/**
 * Render callback of a scene object.
 * @param camera Camera of the viewport being drawn.
 * @param object The object being drawn.
 * @param bufferIndex Graphics bank of the current frame.
 */
typedef void
SceneObjectRender(const RacerCameraState *camera, SceneObject *object, s32 bufferIndex);

/**
 * List prefix of every scene object. Only this prefix is recovered; subtypes extend it, and
 * allocation uses the size of the subtype.
 */
struct SceneObject {
    SceneObjectUpdate *update; /*!< Update callback, called by UpdateSceneObjectList. */
    SceneObjectRender *render; /*!< Render callback, called by the visible scene renderer. */
    u8 unknown[4];             /*!< Unrecovered word at 0x08; no access identified. */
    SceneObject *next;         /*!< Successor in the scene list, or null at the end. */
};

/**
 * Sentinel root of the scene object list; its successor is the first object.
 * @ghidraAddress USA: 0x801833a8
 */
extern SceneObject *g_pSceneObjectListRoot;

/**
 * Non-zero while scene allocations are not appended to the scene list.
 * @ghidraAddress USA: 0x80106410
 */
extern s32 g_nSceneObjectDetachedAllocation;

/**
 * Result of the most recent scene object allocation, or null after a failure.
 * @ghidraAddress USA: 0x80106414
 */
extern SceneObject *g_pLastAllocatedSceneObject;

/**
 * Call the update callback of every object after the list root in order, passing its
 * predecessor, then update active combat effects and pooled racer shots.
 * @pre The list root is non-null and its successor chain ends with null.
 * @ghidraAddress USA: 0x8009f630
 */
void UpdateSceneObjectList(void);

/**
 * Move the successor chain of one scene object to another and end the source chain.
 * @param source Object whose successor becomes the successor of the destination, then null.
 * @param destination Object that receives the successor chain.
 * @ghidraAddress USA: 0x8009fc40
 */
void MoveSceneObjectSuccessors(SceneObject *source, SceneObject *destination);

#endif
