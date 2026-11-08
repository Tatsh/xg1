#ifndef XG1_N64_CHASEFORMATIONINIT_H
#define XG1_N64_CHASEFORMATIONINIT_H

#include "trackpath.h"

/** Runtime racer storage; the full layout is required by placement helpers. */
struct RacerPhysicsStateCandidate;

/** Full six-member formation storage, including its shared path probe. */
struct SixRacerChaseFormationState;

/** Initial separation target, 4,000 world units.
 * @ghidraAddress USA: 0x8009be44
 */
extern const f32 g_flChaseFormationInitialTargetGap;

/**
 * Initialise the shared path probe ahead of a racer along the current track.
 * @param racer Readable reference racer with a valid current path sample and progress.
 * @param probe Writable complete path probe receiving the sampled position and branch state.
 * @param distance Signed distance along the path in world units.
 * @pre Current level path nodes and branch data are initialised and traversable.
 * @ghidraAddress USA: 0x800aafb4
 */
void InitializePathProbeAheadOfRacer(struct RacerPhysicsStateCandidate *racer,
                                     TrackPathProbeCandidate *probe,
                                     f32 distance);

/**
 * Reset a racer at a signed distance along another racer's current track path.
 * Set track-constrained control mode and sound racer index one.
 * @param reference Readable reference racer with valid path samples and progress.
 * @param racer Writable complete destination racer, reset through race-state initialisation.
 * @param distance Signed distance along the path in world units.
 * @pre Current level path nodes and racer resources are initialised and traversable.
 * @ghidraAddress USA: 0x800a6dc0
 */
void InitializeRacerAheadAlongTrackPath(struct RacerPhysicsStateCandidate *reference,
                                        struct RacerPhysicsStateCandidate *racer,
                                        f32 distance);

/**
 * Initialise six chase members behind a probe ahead of the first race-session racer.
 * Reset formation speed, phase, defeated count, and target gap. Derive placement
 * distances from the first racer's signed camera far distance, reloaded after each helper.
 * Initialise each member's longitudinal offset, amplitudes, phases, and phase increments.
 * Preserve lateral offsets, longitudinal oscillation samples, timeout, and current branch.
 * Publish formation back-pointers and member indices to racers one through six,
 * then set the collision racer limit to seven.
 * @param state Nonnull writable complete formation storage, separate from racer storage.
 * @pre At least seven runtime racers and the first racer's complete camera are valid.
 * Current level path nodes, racer resources, and race-state helpers are initialised.
 * @ghidraAddress USA: 0x800ab2c8
 */
void InitializeSixRacerChaseFormation(struct SixRacerChaseFormationState *state);

#endif
