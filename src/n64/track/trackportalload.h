#ifndef XG1_N64_TRACKPORTALLOAD_H
#define XG1_N64_TRACKPORTALLOAD_H

/**
 * @file
 * Loading and rendering of linked track portal pairs.
 */

#include "n64/results/presentation.h"
#include "n64/scene/sceneallocation.h"
#include "n64/track/pathresolve.h"
#include "n64/track/portal.h"
#include "n64/track/recoveryportal.h"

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

/** Convert the sum of the path side widths into the track portal width scale. */
#define TRACK_PORTAL_WIDTH_SCALE 0.005
/** Destination enlargement after rounding the base width to single precision. */
#define TRACK_PORTAL_DESTINATION_WIDTH_SCALE 3.5
/** Fully open interpolation weight for both endpoints. */
#define TRACK_PORTAL_INITIAL_OPENING_WEIGHT 4096.0f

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
