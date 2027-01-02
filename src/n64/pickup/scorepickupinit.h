#ifndef XG1_N64_SCOREPICKUPINIT_H
#define XG1_N64_SCOREPICKUPINIT_H

/**
 * @file
 * Placement and lifecycle set-up of a score pickup on the track surface.
 */

#include "n64/pickup/scorepickupstate.h"

/**
 * Initialise pickup orientation and lifecycle through collision and track-path probes.
 * Start with world up, add signed integer offsets to position, copy the displaced start, and
 * subtract twice each offset from position. Collision resolution may adjust position and up.
 * Find the closest path node, initialise branch indices, saved position, and progress, and resolve
 * the path frame. Normalise the cross product of its selected lateral and forward directions
 * for the final up vector. Copy its forward direction, install artwork, select the available
 * phase, and clear progress, excluded racer, and exclusion duration.
 * @param state Writable complete pickup state; every member is initialised.
 * @param position Writable world XYZ position; modified before collision and path resolution.
 * @param offsetX Signed world X displacement defining the collision segment.
 * @param offsetY Signed world Y displacement defining the collision segment.
 * @param offsetZ Signed world Z displacement defining the collision segment.
 * @param artwork Shared panel pointer installed unchanged; may be null during initialisation.
 * @pre State, position, and artwork storage are disjoint. Collision and track services are
 * initialised. Offset doubling fits signed thirty-two bits. Helpers initialise all selected
 * frame vectors and select branch zero or one. Normalisation requires finite, nonzero length
 * after the cross-product fallback. Unwritten probe fields remain uninitialised until helpers
 * supply them. No status result from either resolver is checked.
 * @ghidraAddress USA: 0x801045e8
 */
void InitializeScorePickupPlacement(ScorePickupState *state,
                                    f32 position[3],
                                    s32 offsetX,
                                    s32 offsetY,
                                    s32 offsetZ,
                                    WavingArtworkPanel *artwork);

#endif
