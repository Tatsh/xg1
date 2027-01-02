#ifndef XG1_N64_RACERDETACH_H
#define XG1_N64_RACERDETACH_H

/**
 * @file
 * Detachment of a racer from the track surface.
 */

/** Existing full racer physics allocation, including its path probe and chassis points. */
struct RacerPhysicsStateCandidate;

/** Detach a racer by displacing its geometry opposite path sample zero's up vector.
 * Copy sample zero regardless of the active branch, normalise the local copy without a
 * zero-length check, and set detached control mode. Subtract 600000 times each normalised
 * component from the rear endpoint, front endpoint twice, secondary point one, secondary
 * point zero, and racer position, in order. Front endpoint subtractions round separately;
 * they are not replaced with a single doubled displacement. The stored path vector is unchanged.
 * Invalidate both current track contact kinds, restore opacity to 255, and enable the
 * finish-motion flag. Velocities, cached contacts, other path state, and other flags remain
 * unchanged. Position and flags are read or written after the normalisation call.
 * @param racer Writable full racer physics allocation with readable path sample zero.
 * @pre Sample zero's squared length is finite and positive in float arithmetic. Normalised
 * components, displacements, and resulting coordinates are representable floats. Calls are
 * serial with geometry and path updates. No allocation or failure result is provided.
 * @ghidraAddress USA: 0x800ab6b8
 */
void OffsetRacerAwayFromTrackSurface(struct RacerPhysicsStateCandidate *racer);

#endif
