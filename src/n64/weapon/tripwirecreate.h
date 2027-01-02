#ifndef XG1_N64_TRIPWIRECREATE_H
#define XG1_N64_TRIPWIRECREATE_H

/**
 * @file
 * Constructor of the travelling track tripwire trap.
 */

#include "n64/weapon/tripwire.h"

/** Allocate and initialise one travelling track tripwire from a racer's current path frame.
 * Request a kind-one combat slot. Exhaustion returns without reading either argument or
 * consuming random values. On success, install update and render callbacks and replace flags
 * with deferred rendering and facing-cull bypass. Copy the supplied position to visible and
 * previous position, then initialise both light banks. Copy the racer's current gravity
 * acceleration into velocity and gravity storage, set travelling phase, copy its complete
 * 164-byte path probe, and select forward direction from that copy's active sample.
 * Initialise the armed countdown to 1000 ticks, angles to zero, beam radius to ten world
 * units, and each angular step to 512 plus an independent bounded random value below 90.
 * Clear cached vertices, invalidate the cached graphics bank, set endpoint scale to the
 * stored float representation of 0.78, and invalidate sound. Other effect payload fields
 * retain recycled contents. Pool linkage, kind, and display-list clearing belong to allocation.
 * @param racer Complete readable 1904-byte racer when allocation succeeds; otherwise unused.
 * @param position Readable three-float world position when allocation succeeds; otherwise unused.
 * @pre Pool slots have their full 624-byte extent and alignment. Racer and position storage
 * remain valid across lighting initialisation and are disjoint from the selected destination.
 * The copied active path sample is zero or one. Helpers preserve valid storage; lighting
 * changes to racer gravity and path are observed, while earlier position copies remain fixed.
 * @ghidraAddress USA: 0x800d2b88
 */
void CreateTrackTripwireTrap(RacerPhysicsStateCandidate *racer, f32 position[3]);

#endif
