#ifndef XG1_N64_PROCEDURALHEAT_H
#define XG1_N64_PROCEDURALHEAT_H

/**
 * @file
 * Procedural heat styles, their shared pool, palettes, and texture generation for each frame.
 */

#include "n64/scene/proceduralquadload.h"
#include "n64/weapon/weaponrender_types.h"

/** Capacity of the scene-managed procedural heat pool. */
enum { PROCEDURAL_HEAT_STYLE_CAPACITY = 4 /*!< Maximum number of allocated shared styles. */ };

/** Complete 60-byte slot extent with unfinished reset-only state after its render view. */
typedef struct {
    ProceduralHeatStyleView view; /*!< Eight sources and the four image/palette pointers. */
    s32 unrecoveredResetState[2]; /*!< At 0x30, zero and random(64) + 256; semantics unresolved. */
    s32 style; /*!< Palette/style selector at 0x38, used when reusing a full pool. */
} ProceduralHeatStyle;

/** Full 288-byte scene allocation; the common word at 0x24 remains unfinished. */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, origin, linkage, and flags. */
    u8 unrecoveredSceneHeaderTail[4]; /*!< At 0x24, not accessed by pool consumers or proven
                                         padding. */
    ProceduralHeatStyle styles[PROCEDURAL_HEAT_STYLE_CAPACITY]; /*!< Fixed-stride shared slots. */
    s32 styleCount;        /*!< Active prefix length at 0x118, normally zero through four. */
    s32 cachedBufferIndex; /*!< Last texture conversion bank selector at 0x11c, normally zero or
                              one. */
} ProceduralHeatPool;

/** Shared scene-managed heat pool, published after successful controller allocation.
 * @ghidraAddress USA: 0x8017a768
 */
extern ProceduralHeatPool *g_pProceduralHeatPool;

/** Six palette pointers, each selecting 48 RGBA16 colours for a heat style.
 * Fresh acquisition indexes the table without a bounds check. Style six reads the first
 * four bytes of the following intensity-to-nibble table as a pointer, as in the ROM.
 * @ghidraAddress USA: 0x80107140
 */
extern const u16 *g_apProceduralHeatPalettes[];

/** Map heat intensities zero through 47 to a four-bit texture value.
 * The ROM table has 48 bytes. The converter performs no upper-bound check.
 * @ghidraAddress USA: 0x80107158
 */
extern u8 g_abProceduralHeatIntensityNibbles[];

/** Convert all 48 visible intensity rows into RGBA16 colour and packed I4 detail textures.
 * Each source row colours the odd output row and colours the preceding even row after a
 * one-unit intensity decay. Both outputs use the same intensity-to-nibble lookup table.
 * @param style Readable palette and 32-by-49 intensity image with writable output textures.
 * @pre Palette and nibble table indices produced by intensity bytes are readable. Output
 * allocations have 1536 RGBA16 texels and 768 packed I4 bytes and do not overlap inputs.
 * @ghidraAddress USA: 0x800b1eac
 */
void ConvertHeatIntensityToRenderTextures(ProceduralHeatStyleView *style);

/**
 * Seed and advance each active style's 32-by-49 intensity simulation.
 * Force the first source centre to sixteen and clear the hidden bottom row. Each source
 * adds intensity minus horizontal distance over [centre-radius, centre+radius), clipped
 * to columns zero through 31. Clamp only above 48; negative results narrow to a byte.
 * After deposition, move each source by random(96) / 32 - 1. Narrow the centre to signed
 * sixteen bits and wrap once at each bound, using a span of 32 - 2 * radius. Both bound
 * tests run in sequence. Finally, copy each following row upward with a one-unit decay
 * for positive values. The hidden source row remains available for the final visible row.
 * Zero and negative active counts do not modify the pool or call the random generator.
 * The active count is read again after every style; texture conversion is a separate callback.
 * @param pool Writable complete pool allocation with valid active style records.
 * @param previous Previous scene node from traversal; unused and may be null.
 * @pre Active count is zero through four, or nonpositive for a no-op. Active intensity
 * allocations have 1568 writable bytes and do not overlap pool or random state. Sources
 * have readable signed centres and byte radii/intensities. The random generator is initialised.
 * Calls are serial with pool acquisition, rendering, and other intensity consumers.
 * @ghidraAddress USA: 0x800b2094
 */
void UpdateProceduralHeatTextureSources(ProceduralHeatPool *pool, SceneObject *previous);

/** Rebuild active heat textures when the requested graphics buffer changes.
 * @param camera Scene camera supplied by the renderer; unused by this callback.
 * @param pool Writable heat pool with allocated textures for each active style.
 * @param bufferIndex Graphics buffer index to compare with the cached value.
 * @pre Active styles have valid intensity, colour, detail, and palette allocations.
 * @ghidraAddress USA: 0x800b22ac
 */
void PrepareProceduralHeatTexturesForFrame(const RacerCameraState *camera,
                                           ProceduralHeatPool *pool,
                                           s32 bufferIndex);

#endif
