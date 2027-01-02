#ifndef XG1_N64_TELEPORTPAIR_H
#define XG1_N64_TELEPORTPAIR_H

/**
 * @file
 * Racer teleport portal pairs.
 */

#include "n64/track/recoveryportal.h"

/** Combat-pool kinds and initial opening duration for a racer teleport pair. */
enum {
    TELEPORT_PORTAL_SOURCE_POOL_KIND = 31,      /*!< Combat-pool code for the opening entrance. */
    TELEPORT_PORTAL_DESTINATION_POOL_KIND = 32, /*!< Combat-pool code for the dormant exit. */
    TELEPORT_PORTAL_OPENING_TICKS = 300 /*!< Initial entrance countdown in simulation ticks. */
};

/** Create an opening teleport entrance and its dormant paired exit at the racer.
 * Allocate the entrance first, install its callbacks and current active-sample position,
 * then allocate the exit. Either allocation failure returns without rollback. After both
 * allocations, copy the current lighting, path samples, and gravity into each endpoint.
 * The entrance width uses the sum of path side widths and PORTAL_WIDTH_SCALE. Both
 * endpoints share the track-style membrane banks. The exit timer and width retain their
 * previous pool contents until later transit phases initialise them.
 * @param racer Readable complete racer with valid active path sample, lighting, and gravity.
 * @pre Combat-pool state and both shared track membrane banks are initialised. The racer
 * and allocated endpoints occupy disjoint storage. Width arithmetic remains finite.
 * @ghidraAddress USA: 0x800d4f8c
 */
void CreateRacerTeleportPortalPair(struct RacerPhysicsStateCandidate *racer);

#endif
