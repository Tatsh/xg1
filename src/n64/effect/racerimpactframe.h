#ifndef XG1_N64_RACERIMPACTFRAME_H
#define XG1_N64_RACERIMPACTFRAME_H

/**
 * @file
 * Construction of the orientation frame of a racer impact effect from a pending impact or a
 * track contact.
 */

#include "n64/effect/racerimpact.h"

/** Consume a pending impact or track contact and construct its effect orientation frame.
 * A nonzero pending flag takes priority. Copy its direction, clear pending, and request
 * controller rumble for 32 eligible effect updates with the ordinary decay schedule.
 * Otherwise require a positive rear or
 * front contact kind, preferring the rear. Negate its velocity correction into the effect,
 * apply impact damage with negated difficulty track damage, clear pending after that helper,
 * and OR the track-contact event into the helper's current event flags. Field protection
 * can block damage without suppressing frame construction or the track-contact event.
 * Normalise direction with the native zero fallback. Start a reference vector at (0,1,0),
 * cross reference with direction into facing, and cross facing with direction into up.
 * Both cross helpers substitute the X axis for an exactly zero result. Repeat while the
 * single-precision square-root length of up is exactly zero after promotion to double,
 * changing reference X to 0.1 after each attempt. Normalise the nonzero up vector without
 * checking again, set racer flash duration to sixty frames, and return one. Facing is not
 * normalised. Helper mutations to directions, racer fields, and flags affect later reads.
 * @param racer Complete writable 1904-byte racer with readable pending and contact state.
 * @param effect Complete writable 344-byte effect, or null when pending is zero and both
 * contact kinds are nonpositive. Only direction, facing, and up fields are written here.
 * @return Zero without gameplay-state writes when no impact or positive contact exists;
 * otherwise one after constructing the frame and setting the flash duration.
 * @pre Nonnull allocations are disjoint and remain valid across helpers. Contact handling
 * requires the difficulty pointer to address the first member of a complete 24-byte
 * RaceSessionDifficultyParametersCandidate. Geometry is finite and each helper satisfies
 * its arithmetic bounds. The retry loop terminates with a nonzero up length. Calls are serial.
 * @ghidraAddress USA: 0x800b3694
 */
s32 InitializeRacerImpactFrame(RacerPhysicsStateCandidate *racer,
                               RacerImpactEffectCandidate *effect);

#endif
