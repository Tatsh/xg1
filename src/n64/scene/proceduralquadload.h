#ifndef XG1_N64_PROCEDURALQUADLOAD_H
#define XG1_N64_PROCEDURALQUADLOAD_H

/**
 * @file
 * Shared procedural heat texture styles and the loader of the textured quads that display them.
 */

#include "n64/graphics/directionalquad.h"
#include "n64/race/raceinit.h"

/** One four-byte heat source contributing to the bottom intensity row. */
typedef struct {
    s16 x;        /*!< Horizontal texel centre, moved and wrapped within the source radius. */
    u8 radius;    /*!< Horizontal influence radius in texels. */
    u8 intensity; /*!< Peak contribution before distance subtraction and saturation. */
} ProceduralHeatSource;

/**
 * Verified 48-byte prefix of a 60-byte procedural heat style.
 * The remaining words include unfinished reset-only state and the style selector.
 * Do not allocate, copy, or stride styles using this prefix.
 */
typedef struct {
    ProceduralHeatSource sources[8]; /*!< Eight moving sources for the bottom intensity row. */
    const u16 *palette;              /*!< Intensity-to-RGBA16 colour table selected by the style. */
    u16 *colorTexture;               /*!< Allocated 32-by-48 RGBA16 render image. */
    u8 *intensity;                   /*!< 32-by-49 simulation bytes, including the source row. */
    u8 *detailTexture;               /*!< Allocated 32-by-48 packed I4 render image. */
} ProceduralHeatStyleView;

/** Initial scale of one, also used when the horizontal placement scale is zero. */
#define PROCEDURAL_QUAD_DEFAULT_SCALE 1.0f
/** Multiply the integer direction length by 0.005 for vertical scale. */
#define PROCEDURAL_QUAD_VERTICAL_SCALE_PER_UNIT 0.005
/** Convert the signed placement size from 16.16 units to float. */
#define PROCEDURAL_QUAD_SIZE_SCALE (1.0f / 65536.0f)

/**
 * Acquire one of four shared heat styles, reusing a pool entry when all entries are occupied.
 * A fresh slot allocates RGBA16, intensity, and I4 buffers in order, selects its palette,
 * resets two unfinished words, and records its selector. Fill visible colour texels with
 * opaque black and clear intensity and detail storage. Eight random source centres start
 * with radius and intensity six; source zero receives radius and intensity fifteen.
 * Increment the captured pool's current count after all random calls. At capacity, choose
 * a random starting slot and search four selectors cyclically. Return the first match,
 * or the starting slot after a full miss. Reuse does not reset or recolour the slot.
 * @param style Palette/style selector; zero through five address valid palette pointers.
 * Six reads the following nibble table as a pointer when creating a new entry, as in the ROM.
 * @return Nonnull style prefix in the initialised heat pool; allocation failures are unchecked.
 * @pre Heat pool has a count from zero through four. Resource arena and random generator are
 * initialised, required allocations succeed, and fresh buffers do not overlap pool storage.
 * Palette-safe fresh acquisition requires a selector from zero through five. Full-pool reuse
 * accepts any signed selector, including a miss. Calls are serial with heat update and rendering.
 * @ghidraAddress USA: 0x800b2324
 */
ProceduralHeatStyleView *AcquireProceduralTextureStyle(s32 style);

/**
 * Allocate a procedural textured quad and consume one 32-byte scene placement.
 * Convert position to float, copy RGB, set deferred rendering, and initialise scale to one.
 * Vertical scale is the integer extent-vector length times 0.005. Horizontal scale converts
 * signed 16.16 size and substitutes one for zero; depth scale remains one. Attached placement
 * resolves the negated path up vector; detached placement uses (0,1,0). Texture values five
 * through eleven select styles zero through six; all other byte values select style zero.
 * Copy shared texture pointers and initialise the scale-cache frame to the current frame minus one.
 * Style six is accepted by the original selector but exceeds the six-pointer palette table.
 * @param record Readable placement after successful allocation; unused on allocation failure.
 * @return Always 32, including allocation failure.
 * @pre Scene, path, and heat services are initialised. Placement and allocation do not overlap.
 * Direction-square sum fits signed 32 bits. Attached path resolution supplies finite up components.
 * Palette-safe fresh style allocation excludes texture eleven.
 * Existing unfinished placement, style-tail, and quad ranges remain unreconstructed.
 * @ghidraAddress USA: 0x800b1768
 */
s32 LoadProceduralTextureBillboard(const RaceMarkerSceneRecordCandidate *record);

#endif
