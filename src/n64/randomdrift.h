#ifndef XG1_N64_RANDOMDRIFT_H
#define XG1_N64_RANDOMDRIFT_H

#include "n64/drafts/weaponrender_types.h"

/**
 * Full 56-byte drift controller allocation with unfinished common storage at 0x24.
 * Constructor and updater never access the common word; its purpose remains unresolved.
 */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene prefix; rendering is disabled. */
    u8 unrecoveredSceneHeaderTail[4]; /*!< Unresolved common scene bytes, not proven padding. */
    f32 target[3];                    /*!< XYZ displacement targets; construction sets (5, 0, 0). */
    s32 targetTicks; /*!< Zero selects new targets; other values decrement once per update. */
} RandomDriftSceneObject;

/** Scene-position Y initializer, 1.0f. @ghidraAddress USA: 0x8009c220 */
extern const f32 g_flRandomDriftInitialPositionY;
/** Scene-position Z initializer, 2.0f. @ghidraAddress USA: 0x8009c224 */
extern const f32 g_flRandomDriftInitialPositionZ;
/** Initial horizontal target, 5.0f. @ghidraAddress USA: 0x8009c228 */
extern const f32 g_flRandomDriftInitialTargetX;

/** Allocate a scene controller for randomized horizontal particle drift.
 * @pre Scene allocation is initialized and can provide a 56-byte object.
 * @ghidraAddress USA: 0x800b31f8
 */
void InitializeRandomHorizontalDrift(void);

/** X displacement step per update, equal to 0.2 in single precision.
 * @ghidraAddress USA: 0x8009c22c
 */
extern const f32 g_flSceneParticleDriftStepX;

/** Y displacement step per update, equal to 0.1 in single precision.
 * @ghidraAddress USA: 0x8009c230
 */
extern const f32 g_flSceneParticleDriftStepY;

/** Z displacement step per update, equal to 0.2 in single precision.
 * @ghidraAddress USA: 0x8009c234
 */
extern const f32 g_flSceneParticleDriftStepZ;

/**
 * Select horizontal targets periodically and approach all three stored targets.
 * A zero timer draws X and Z independently as (random(400) - 200) / 40, with integer
 * division towards zero, then draws a new delay of random(400) + 100. A nonzero timer
 * decrements without reselection. Construction supplies an initial delay of 500.
 * Each current-minus-target difference is truncated to a signed integer. A zero
 * difference preserves the current component, including sub-unit differences.
 * Otherwise, a magnitude below the axis step snaps to the target; other magnitudes
 * move by the axis step. Normal steps below one make the snap branch unreachable.
 * @param object Writable complete controller allocation with initialised targets and timer.
 * @param previous Previous scene node from traversal; unused and may be null.
 * @pre Shared drift, targets, and subtraction results are finite. Truncated differences
 * fit signed 32 bits and exclude its minimum. Timer decrement fits signed 32 bits.
 * Random generator state is initialised. Calls are serial with other drift users.
 * @ghidraAddress USA: 0x800b3288
 */
void UpdateRandomHorizontalDrift(RandomDriftSceneObject *object, SceneObject *previous);

#endif
