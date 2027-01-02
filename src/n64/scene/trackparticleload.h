#ifndef XG1_N64_TRACKPARTICLELOAD_H
#define XG1_N64_TRACKPARTICLELOAD_H

/**
 * @file
 * Construction of twelve-particle sprite emitters from scene-stream placements.
 */

#include "n64/effect/spriteparticleupdate.h"
#include "n64/race/raceinit.h"

/**
 * Create a twelve-particle emitter from a 32-byte scene placement when local players are below two.
 * Suppression and allocation failure return without reading the record. Otherwise allocate
 * 552 bytes, install update/render callbacks, copy alternateAtlas unchanged, enable generic
 * culling bypass, and convert signed placement coordinates to floats. Resolve a local path
 * probe and negate its output up vector. Nonzero alternateAtlas or loaded track indices at
 * least twelve select the placement's signed extent components as a direction, normalised
 * with zero-vector fallback. Otherwise negate the selected path-sample direction.
 * Set lastVisibleTick to -65536. Clear all twelve particle ages and both velocity vectors;
 * initialise each particle position from the emitter origin. Other allocation bytes persist.
 * @param record Readable complete placement when allocation succeeds below the player cutoff.
 * Its extent halfwords provide launch direction only in the placement-direction branch.
 * @param alternateAtlas Zero selects the default atlas; nonzero selects the alternate atlas
 * and placement direction. The original signed value is stored without Boolean conversion.
 * @return Always 32, including player suppression and allocation failure.
 * @pre Scene and path services are initialised. Path resolution produces a valid active sample
 * and finite up/direction components. Helpers preserve record and object storage; updates to
 * position, record direction, and loaded track index are observed after the respective calls.
 * Placement and allocation do not overlap. Existing unrecovered placement and emitter bytes
 * remain unfinished; the constructor neither interprets nor clears them.
 * @ghidraAddress USA: 0x80101d70
 */
s32 LoadTrackTwelveParticleEmitter(const RaceMarkerSceneRecordCandidate *record,
                                   s32 alternateAtlas);

#endif
