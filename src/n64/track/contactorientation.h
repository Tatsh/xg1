#ifndef XG1_N64_CONTACTORIENTATION_H
#define XG1_N64_CONTACTORIENTATION_H

/**
 * @file
 * Orientation of an effect from the contact correction of a racer.
 */

#include "n64/effect/contacteffect.h"
#include "n64/race/racerphysics.h"

/** Orient and position an effect using an eligible racer contact correction.
 * Require a velocity-contact bit on either contact. Prefer the front contact when its bit
 * is set and every velocity-correction component is nonzero; otherwise try the rear with
 * the same component checks. Store surface correction minus velocity correction as direction.
 * An entirely zero difference returns failure after those direction stores. Otherwise normalise
 * direction and seed up with positive X when normalised Y is exactly positive or negative one,
 * positive Y otherwise.
 * Cross seed with direction into a temporary vector, then that vector with direction into up,
 * and normalise up. Position becomes racer position plus contactOffset times direction.
 * Double comparisons preserve the original float-to-double tests. There is no epsilon or
 * general finite-value check. Shared unfinished effect and racer fields remain unfinished.
 * @param object Writable original effect storage. Fields outside direction, up, and position
 * retain their contents. The existing candidate type is not a complete allocation contract.
 * @param racer Readable racer position and both complete movement-contact records.
 * @return One after orientation and positioning; zero for ineligible contacts or zero difference.
 * @pre Storage is valid through all synchronous vector helpers. Successful normalisation
 * receives finite nonzero vectors with positive representable squared lengths. The contact
 * offset and racer coordinates are valid for the resulting single-precision arithmetic.
 * @ghidraAddress USA: 0x80105c8c
 */
s32 OrientEffectFromRacerContact(RacerContactEffectCandidate *object,
                                 RacerPhysicsStateCandidate *racer);

#endif
