#ifndef XG1_N64_DRAFTS_TRACKPORTALLOAD_H
#define XG1_N64_DRAFTS_TRACKPORTALLOAD_H

#include "n64/drafts/pathresolve.h"
#include "n64/portal.h"
#include "n64/presentation.h"
#include "n64/recoveryportal.h"
#include "n64/sceneallocation.h"

/** Linked portal stream record, including seven unfinished serialised header bytes. */
typedef struct {
    u8 kind; /*!< Scene-stream discriminator, five for a linked track portal pair. */
    u8 unrecoveredHeader[7]; /*!< Unread bytes at offsets one through seven; padding is unproved. */
    s32 sourcePosition[3];   /*!< Integer entrance world coordinates. */
    s32 destinationPosition[3]; /*!< Integer exit world coordinates. */
} TrackPortalSceneRecord;

/** Constructor path selection and input stream stride. */
enum {
    TRACK_PORTAL_RECORD_BYTES = 32, /*!< Byte advance returned even after allocation failure. */
    TRACK_PORTAL_FIND_CLOSEST = 1   /*!< Recompute the initial closest path node. */
};

/** Convert the sum of the path side widths into the track portal width scale.
 * @ghidraAddress USA: 0x8009ddd0
 */
extern const f64 g_dTrackPortalWidthScale;
/** Destination enlargement after rounding the base width to single precision.
 * @ghidraAddress USA: 0x8009ddd8
 */
extern const f64 g_dTrackPortalDestinationWidthScale;
/** Fully open interpolation weight for both endpoints.
 * @ghidraAddress USA: 0x8009dde0
 */
extern const f32 g_flTrackPortalInitialOpeningWeight;

/** Initialise the gravity vector to zero X/Z and the original downward Y acceleration.
 * The unfinished leading word becomes one.
 * @param gravity Writable complete sixteen-byte gravity record.
 * @ghidraAddress USA: 0x8004e320
 */
void InitializeGravityVector(GravityVectorCandidate *gravity);

/** Initialise paired path tracking from a world position.
 * @param position Readable world position, copied into the probe's initial position.
 * @param probe Writable complete probe; nodeIndices[0] must be valid when recomputation is
 * disabled.
 * @param recomputeClosest Nonzero selects the closest node, zero preserves nodeIndices[0].
 * @pre Path metadata is initialised when closest-node search is enabled.
 * @ghidraAddress USA: 0x8004ebf4
 */
void InitializeTrackPathProbe(f32 position[3],
                              TrackPathProbeCandidate *probe,
                              s32 recomputeClosest);

/** Record the alternate display-list cursor and render a nondormant track portal membrane.
 * @param camera Readable racer camera for membrane rendering.
 * @param object Writable complete track endpoint with initialised transit state.
 * @param bufferIndex Reflection and vertex bank, zero or one.
 * @pre Display-list storage and the selected membrane bank are valid.
 * @ghidraAddress USA: 0x800d6870
 */
void RenderTrackPortalEndpoint(const RacerCameraState *camera,
                               TrackPortalEndpoint *object,
                               s32 bufferIndex);

/** Allocate destination then source endpoints for a linked track portal pair.
 * Resolve both integer positions to active track samples, initialise lighting and gravity,
 * and reuse the shared second membrane bank pair. Destination width is enlarged after a
 * single-precision rounding step. Pair links target transit records. Both endpoints start
 * active and fully open. Unwritten scene, transit, and stream storage remains unfinished.
 * Allocation failure consumes the record without rollback; the first endpoint may remain
 * partially initialised if the second allocation fails.
 * @param record Readable complete 32-byte linked portal record.
 * @return Byte advance, always TRACK_PORTAL_RECORD_BYTES.
 * @pre Scene allocation, track lookup, ambient lighting, and membrane banks are initialised.
 * Resolved active samples are zero or one. Inputs remain readable through both allocations.
 * @ghidraAddress USA: 0x800d4c34
 */
s32 LoadLinkedTrackPortalPair(TrackPortalSceneRecord *record);

#endif
