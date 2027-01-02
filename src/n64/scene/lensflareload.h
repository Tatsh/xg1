#ifndef XG1_N64_LENSFLARELOAD_H
#define XG1_N64_LENSFLARELOAD_H

/**
 * @file
 * Lens flare placements, the reusable flare pool, and the loader and update of flare sources.
 */

#include "n64/scene/lensflarerender.h"

/** Serialised flare and reusable-pool extents observed in the scene loaders. */
enum {
    LENS_FLARE_PLACEMENT_HEADER_BYTES = 8,    /*!< Tag and extent bytes before position. */
    LENS_FLARE_PLACEMENT_PARAMETER_BYTES = 7, /*!< Unread bytes between position and RGB. */
    LENS_FLARE_SCENE_HEADER_TAIL_BYTES = 4,   /*!< Unresolved word after scene flags. */
    LENS_FLARE_REUSABLE_CAPACITY = 16         /*!< Number of reusable flare slots. */
};

/** Scene-stream flare placement prefix with only consumed fields interpreted. */
typedef struct {
    u8 unreadStreamHeader[LENS_FLARE_PLACEMENT_HEADER_BYTES]; /*!< Tag and extent at 0x00..0x07. */
    s32 position[3]; /*!< Signed world position at 0x08..0x13. */
    u8 unreadParameters[LENS_FLARE_PLACEMENT_PARAMETER_BYTES]; /*!< Unread 0x14..0x1a. */
    u8 color[3];                                               /*!< Source RGB at 0x1b..0x1d. */
    u8 disabled;   /*!< Initial disabled state at 0x1e. */
    u8 unreadTail; /*!< Last unread stream byte at 0x1f. */
} LensFlarePlacementRecord;

/** Reusable flare pool prefix through the per-slot activation records. */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene object prefix through flags. */
    u8 unreadSceneWord[LENS_FLARE_SCENE_HEADER_TAIL_BYTES]; /*!< Unresolved word at 0x24. */
    LensFlareSource *sources[LENS_FLARE_REUSABLE_CAPACITY]; /*!< Source pointers at 0x28. */
    s32 available[LENS_FLARE_REUSABLE_CAPACITY];            /*!< Availability flags at 0x68. */
    s32 active[LENS_FLARE_REUSABLE_CAPACITY +
               1]; /*!< Activation flags and cleared terminal slot at 0xa8. */
} ReusableLensFlarePoolPrefix;

/** Default all-white source placement reused to populate the flare pool.
 * @ghidraAddress USA: 0x8010e0a8
 */
extern const LensFlarePlacementRecord g_sDefaultReusableLensFlarePlacement;

/** Reusable flare pool shared by acquisition and release routines.
 * @ghidraAddress USA: 0x8017f55c
 */
extern ReusableLensFlarePoolPrefix *g_pReusableLensFlarePool;

/** Adjust each view's visibility according to projection and occlusion state.
 * @param object Writable complete flare source.
 * @param previous Unused preceding scene object.
 * @pre The active viewport count is between zero and four, and each active
 * visibility starts between zero and 255.
 * @ghidraAddress USA: 0x800ff128
 */
void UpdateSceneLensFlareSource(SceneObject *object, SceneObject *previous);

/** Create a scene flare, registering it globally and optionally in a reusable pool.
 * @param recordData Readable complete 32-byte flare placement.
 * @param kind One of the lens-flare rendering kinds.
 * @param pool Optional writable reusable-pool prefix.
 * @param slot Valid pool index when pool is nonnull.
 * @return Placement byte advance, including on capacity or allocation failure.
 * @pre The scene allocator and flare registry are initialised. The pool and slot are
 * valid when supplied; no bounds check is performed for the pool slot.
 * @ghidraAddress USA: 0x800fefb8
 */
s32 LoadSceneLensFlareSource(const void *recordData,
                             s32 kind,
                             ReusableLensFlarePoolPrefix *pool,
                             s32 slot);

#endif
