#ifndef XG1_N64_DRAFTS_RACERRESET_H
#define XG1_N64_DRAFTS_RACERRESET_H

#include "racerphysics.h"

/**
 * Place and reset a racer for a race or path recovery, provided a model is attached.
 * A null model makes the routine preserve all racer state. Otherwise model origins are rotated
 * to the supplied direction and translated to the supplied world position. Chassis separation
 * must be nonzero. Vehicle parameters must be readable. Effects are allocated once; allocation
 * failures do not prevent the effects-initialised flag from being set. Several explicitly
 * unfinished fields receive their original reset values without inferred gameplay semantics.
 * @param racer Writable complete racer record; must be nonnull.
 * @param direction Three readable components for guAlign; required when a model is attached.
 * @param position Three readable world coordinates; may alias racer chassis endpoints.
 * @param findClosestNode Nonzero queries a closest node; zero preserves the first node index.
 * @ghidraAddress USA: 0x8004ee58
 */
void InitializeRacerRaceState(RacerPhysicsStateCandidate *racer,
                              f32 direction[3],
                              f32 position[3],
                              s32 findClosestNode);

/**
 * Find the closest eligible track path node to a world position.
 * @param x World X coordinate.
 * @param y World Y coordinate.
 * @param z World Z coordinate.
 * @return Selected node index, or -1 when a path-node list is unavailable.
 * @ghidraAddress USA: 0x8004eaec
 */
s32 FindClosestTrackPathNode(f32 x, f32 y, f32 z);

/**
 * Allocate and initialise the scene effect associated with racer contact.
 * @param racer Racer with a readable model and lifetime extending through the effect.
 * @return One, including allocation failure.
 * @ghidraAddress USA: 0x80105ba0
 */
s32 CreateRacerContactEffect(RacerPhysicsStateCandidate *racer);

/**
 * Allocate a racer weapon controller and initialise its shared lighting and callbacks.
 * @param racer Racer with readable model state and lifetime extending through the controller.
 * @return Controller pointer, or null on allocation failure.
 * @ghidraAddress USA: 0x800c6884
 */
struct RacerWeaponControllerCandidate *
CreateRacerWeaponController(RacerPhysicsStateCandidate *racer);

/**
 * Allocate and initialise the racer impact scene effect; allocation failure omits the effect.
 * @param racer Racer with readable model state and lifetime extending through the effect.
 * @return Original constant 22, including allocation failure; the reset caller ignores it.
 * @ghidraAddress USA: 0x800b34a8
 */
s32 CreateRacerImpactEffect(RacerPhysicsStateCandidate *racer);

/**
 * Allocate the racer triangle-particle scene object and its particle storage.
 * @param racer Racer with readable model state and lifetime extending through the emitter.
 * @return Emitter pointer, or null when the scene-object allocation fails.
 * @ghidraAddress USA: 0x80100fa8
 */
RacerTriangleParticleEmitter *CreateRacerTriangleParticlePool(RacerPhysicsStateCandidate *racer);

#endif
