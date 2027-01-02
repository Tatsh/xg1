#ifndef XG1_N64_VISIBLESCENE_H
#define XG1_N64_VISIBLESCENE_H

/**
 * @file
 * Visibility flags and the renderer that culls scene objects and emits deferred display lists.
 */

#include "n64/effect/areaexplosion.h"
#include "n64/effect/combateffect.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/weapon/pooledshots.h"

/** Visibility masks and original renderer storage limits. */
enum {
    VISIBLE_SCENE_DEFERRED = 1, /*!< Queue the post-callback display list for distance sorting. */
    VISIBLE_SCENE_IGNORE_FACING = 2,  /*!< Bypass the camera-direction dot-product test. */
    VISIBLE_SCENE_HIDDEN = 4,         /*!< Skip the object and its render callback. */
    VISIBLE_SCENE_IGNORE_CULLING = 8, /*!< Bypass both culls for ordinary scene objects only. */
    VISIBLE_SCENE_CULL_MARGIN = 500,  /*!< Distance added to the camera far clip, in world units. */
    VISIBLE_SCENE_MATRIX_STOP = 350,  /*!< Original matrix-count stop threshold. */
    VISIBLE_SCENE_DEFERRED_CAPACITY = 100 /*!< Entries in the original stack queue. */
};

/** Eight-byte N64 entry sorted by descending signed distance, with stable ties. */
typedef struct {
    Gfx *displayList;    /*!< Post-callback display list, emitted after pooled shots. */
    s32 squaredDistance; /*!< Sum of squared, truncated relative coordinates in world units. */
} VisibleSceneDeferredEntry;

/**
 * Render ordinary scene nodes and pooled combat effects, then deferred display lists.
 * Ordinary mask 8 bypasses both culls; pooled effects always receive the axis test. Mask 2
 * bypasses facing, mask 4 suppresses rendering, and mask 1 queues post-callback geometry.
 * Facing rejects nonnegative eye-minus-position dot target-minus-eye. Axis bounds are
 * inclusive. Matrix counts of at least 350 stop ordinary traversal after a non-hidden node
 * and suppress pooled shots; pooled combat-effect traversal continues independently.
 * Deferred lists sort from farthest to nearest with stable ties. Each relative coordinate
 * is truncated before squaring. Callbacks may change flags, positions, lists, and successors.
 * @param camera Readable full camera record with finite view coordinates and far clip distance.
 * @param bank Graphics bank, zero or one, forwarded unchanged to every render callback.
 * @pre Scene lists are acyclic and ordinary list root is nonnull. Every traversed node has
 * its complete original allocation and a valid render callback when visible. Combined
 * deferred entries do not exceed 100. Coordinates permit signed integer conversion and
 * squared distances fit signed 32 bits. Far clip plus 500 and its negation fit signed 32 bits.
 * Graphics storage has room for callback output and one command per deferred list. Shared
 * pooled-effect subtype layouts remain partial; this routine uses only their verified fields.
 * @ghidraAddress USA: 0x8009f690
 */
void RenderVisibleSceneObjects(RaceViewportCameraCandidate *camera, s32 bank);

#endif
