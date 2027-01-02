#ifndef XG1_N64_SWAYPROPCREATE_H
#define XG1_N64_SWAYPROPCREATE_H

/**
 * @file
 * Construction of swaying and rotating track props from scene-stream placements.
 */

#include "n64/race/raceinit.h"

/** Placement stride, signed player-count cutoffs, and initial RSP lighting colours. */
enum {
    SWAY_PROP_PLACEMENT_BYTES = 32,    /*!< Stream advance on success, suppression, or failure. */
    SWAY_PROP_CREATE_PLAYER_LIMIT = 3, /*!< Suppress allocation at this signed count or above. */
    SWAY_PROP_FLARE_PLAYER_LIMIT = 2,  /*!< Skip the optional flare at this count or above. */
    SWAY_PROP_INITIAL_AMBIENT = 128,   /*!< Ambient RGB and duplicate RGB bytes. */
    SWAY_PROP_INITIAL_LIGHT = 255      /*!< Directional RGB and duplicate RGB bytes. */
};

/** Length multiplier applied after normalising the placement's signed direction. */
#define SWAY_PROP_INITIAL_AXIS_SCALE 2.0f
/** Scale of the negated path up vector before truncation to signed RSP direction bytes.
 * @ghidraAddress USA: 0x8009f1f0
 */
#define SWAY_PROP_LIGHT_DIRECTION_SCALE 127.0f

/** Creation sequence incremented only after the primary allocation succeeds.
 * @ghidraAddress USA: 0x8010e600
 */
extern s32 g_nSwayPropCreationSequence;

/** Create a rotating or sine-bending prop and optionally attach a flare and billboard.
 * A signed local-player count of three or more suppresses the entire construction. Otherwise
 * allocate a complete 128-byte prop, install callbacks, increment its phase sequence, and
 * initialise position from the placement's signed integer coordinates. Resolve a temporary
 * path probe without moving the prop to its path samples. Bending mode normalises the three
 * signed halfwords at offsets two, four, and six and doubles their length; rotating mode uses
 * the negated path up vector. Cross the axis with the selected path forward vector for the
 * bending direction. Initialise ambient grey, directional white, negated path-up light direction,
 * zero deflection, zero axial offset, and no cached racer. Common unfinished header bytes and
 * RSP light slot padding retain their previous contents.
 * In bending mode reread player count and load a ghost-only flare below two, capturing the
 * last-published scene object even on failure. Load a billboard and capture the published
 * pointer for every bending mode. Rotating mode clears both child pointers.
 * @param record Readable complete 32-byte placement shared with billboard/flare loaders. The
 * existing billboard extent view supplies direction halfwords for this constructor; the shared
 * record's unfinished fields are not resolved by this view.
 * @param swayEnabled Zero selects rotation; every nonzero value selects bending and attachments.
 * @return Always SWAY_PROP_PLACEMENT_BYTES, including primary allocation failure or suppression.
 * @pre Scene, path, and resource services are initialised. Bending direction is nonzero.
 * Path resolution supplies active sample zero or one and finite vectors. Services preserve
 * readable placement and writable primary object storage through all helper calls.
 * @ghidraAddress USA: 0x80103410
 */
s32 CreateSwayingTrackProp(RaceMarkerSceneRecordCandidate *record, s32 swayEnabled);

#endif
