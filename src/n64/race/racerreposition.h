#ifndef XG1_N64_RACERREPOSITION_H
#define XG1_N64_RACERREPOSITION_H

/**
 * @file
 * Repositioning of a racer at the next flagged path node.
 */

#include "n64/race/racerai.h"
#include "n64/track/pathframe.h"
#include "n64/weapon/weaponupdate.h"

/** Half-length in world units of the cast along the normalised sample up vector.
 * @ghidraAddress USA: 0x8009bb88
 */
#define RACER_REPOSITION_CAST_HALF_LENGTH 140.0f
/** Offset opposite the sample up vector from the resolved rear endpoint, in world units.
 * @ghidraAddress USA: 0x8009bb8c
 */
#define RACER_REPOSITION_SUPPORT_OFFSET 40.0f
/** Front-to-rear chassis separation along the sample forward vector, in world units.
 * @ghidraAddress USA: 0x8009bb90
 */
#define RACER_REPOSITION_CHASSIS_LENGTH 80.0f
/** Weight of the front endpoint relative to the rear when updating the rendered midpoint.
 * @ghidraAddress USA: 0x8009bb94
 */
#define RACER_REPOSITION_MIDPOINT_WEIGHT 0.5f

/**
 * Reposition a racer at the next path node with the transition-end attribute.
 * Follow links from the saved transition node until the attribute is present, then rebuild
 * sample zero from that node and its two successors. The alternate sample index becomes -1.
 * Normalise the resolved up vector and cast 140 units either side of the sample position.
 * The cast's possibly modified end supplies the rear support point; its return status and
 * output normal are ignored. Offset the rear opposite up by 40 units and the front forward
 * by 80 units. Zero both chassis velocities and copy endpoints and velocities to their
 * secondary histories. Refresh last front/rear probe positions from the corresponding endpoints.
 * Store the chassis midpoint as position and set finishMovementFlag to one.
 * @param racer Nonnull writable complete racer with a readable saved transition node index.
 * @pre Level runtime, root, and path nodes exist. Link traversal terminates at a flagged node.
 * All selected and successor nodes are readable, including nodes[-1] if a terminal link occurs.
 * Position conversion and intermediate arithmetic are finite; the resolved up vector is nonzero.
 * Path data does not overlap writable racer storage. Collision services are initialised.
 * @ghidraAddress USA: 0x800a695c
 */
void RepositionRacerAtNextFlaggedPathNode(RacerPhysicsStateCandidate *racer);

#endif
