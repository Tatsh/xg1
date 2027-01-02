#ifndef XG1_N64_CHASEFORMATIONINIT_H
#define XG1_N64_CHASEFORMATIONINIT_H

/**
 * @file
 * Placement of racers and path probes ahead along the track, and initialisation of the six-racer
 * chase formation.
 */

#include "n64/track/trackpath.h"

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
 * Start at the selected path node's integer position converted to floats.
 * Walk whole segments and advance at least once, including for zero or negative distance.
 * A terminal next record resumes through the current node's raw branch link. Preserve the
 * racer's high lap-progress bits and add one lap for each zero-progress arrival. Initialise
 * the probe at the final node position without a closest-node search, publish the accumulated
 * lap bits, then resolve branch samples using the final traversed segment direction.
 * @param racer Readable reference racer with a valid current path sample and progress.
 * @param probe Writable complete path probe receiving the sampled position and branch state.
 * @param distance Signed distance along the path in world units.
 * @pre Current level path nodes and branch data are initialised and traversable. The racer
 * and output probe are distinct. All evaluated links, including sentinel-adjacent records,
 * are readable. Traversal terminates, and floating-point calculations remain finite.
 * @ghidraAddress USA: 0x800aafb4
 */
void InitializePathProbeAheadOfRacer(struct RacerPhysicsStateCandidate *racer,
                                     TrackPathProbeCandidate *probe,
                                     f32 distance);

/**
 * Reset a racer after walking whole segments along another racer's current track path.
 * Walk at least one segment, even for zero or negative distance. At terminal records,
 * resume through the preceding node's branch link. Count each zero-progress arrival
 * as a lap increment, preserving the reference's initial high progress bits.
 * Offset the arrival position by the following node's up vector scaled by 50/4096.
 * Reset race state using the next segment direction, then resolve the destination probe.
 * Set track-constrained control mode and sound racer index one.
 * Clear the original four-byte control range at 0x6fc; its purpose remains unfinished.
 * @param reference Readable reference racer with valid path samples and progress.
 * @param racer Writable complete destination racer, reset through race-state initialisation.
 * @param distance Signed distance along the path in world units.
 * @pre Current level path nodes and racer resources are initialised and traversable.
 * All accessed links, including sentinel-adjacent records, are readable. Traversal
 * terminates, segment arithmetic is finite, and reference and destination are distinct.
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

/**
 * Offset each active chase racer away from the track surface.
 * @param state Readable formation with valid racer pointers for every active member.
 * @pre The member count fits the six-member array.
 * @ghidraAddress USA: 0x800ab898
 */
void DetachChaseFormationFromTrackSurface(struct SixRacerChaseFormationState *state);

#endif
