#ifndef XG1_N64_DRAFTS_PORTALWAVES_H
#define XG1_N64_DRAFTS_PORTALWAVES_H

#include "n64/libultra/include/gbi.h"
#include "n64/scene.h"

/** Membrane dimensions, impulse timing, and impulse selection limits. */
enum {
    PORTAL_WAVE_SIDE = 10,          /*!< Samples in each row and column. */
    PORTAL_WAVE_SAMPLES = 100,      /*!< Samples in each contiguous scalar grid. */
    PORTAL_WAVE_IMPULSE_MASK = 3,   /*!< Inject an impulse when the low two update bits are zero. */
    PORTAL_WAVE_RANDOM_RANGE = 3,   /*!< Exclusive random bound for each impulse coordinate. */
    PORTAL_WAVE_IMPULSE_COLUMN = 4, /*!< First of three possible impulse columns. */
    PORTAL_WAVE_IMPULSE_ROW = 5     /*!< First of three possible impulse rows. */
};

/** Complete 856-byte allocation with unfinished common scene-header storage.
 * The two 100-float grids are row-major. Boundary samples are replaced with zero each update.
 * Constructors and simulation/render callbacks do not establish semantics for bytes 0x24..0x27;
 * the explicit range remains unfinished, not proven alignment padding.
 */
typedef struct {
    SceneObject scene; /*!< Common callbacks and linkage, with inherited unresolved bytes. */
    f32 position[3];   /*!< Common scene position; spatial culling is bypassed for this object. */
    Gfx *displayListStart; /*!< Common deferred-list pointer; unused by the membrane simulation. */
    u32 renderFlags;       /*!< Constructor assigns bit three to bypass spatial culling. */
    u8 unrecoveredSceneHeaderTail[4];  /*!< Unresolved common scene bytes at offset 0x24. */
    f32 height[PORTAL_WAVE_SAMPLES];   /*!< Local membrane Z displacement, at offset 0x28. */
    f32 velocity[PORTAL_WAVE_SAMPLES]; /*!< Per-update Z displacement, at offset 0x1b8. */
    Vtx *vertices[2]; /*!< Recovery grid vertex banks last allocated by the shared constructor. */
    u32 updateTick;   /*!< Incremented after filtering; low two bits select impulse updates. */
    u32 lastNormalFrame; /*!< Render frame last used for shared vertex normals and Z positions. */
} PortalMembraneSimulation;

/** Positive velocity impulse at a selected sample with nonnegative velocity.
 * @ghidraAddress USA: 0x8009deec
 */
extern const f32 g_flPortalWavePositiveImpulse;
/** Negative velocity impulse at a selected sample with negative velocity.
 * @ghidraAddress USA: 0x8009def0
 */
extern const f32 g_flPortalWaveNegativeImpulse;
/** Selected impulse multiplier applied at four additional flat indices.
 * @ghidraAddress USA: 0x8009def4
 */
extern const f32 g_flPortalWaveNeighborImpulseScale;
/** Height-proportional restoring acceleration after displacement integration.
 * @ghidraAddress USA: 0x8009def8
 */
extern const f64 g_dPortalWaveRestoringScale;
/** Weight of each diagonal sample in the eight-neighbour filter.
 * @ghidraAddress USA: 0x8009df00
 */
extern const f64 g_dPortalWaveDiagonalWeight;
/** Weight of each axial sample in the eight-neighbour filter.
 * @ghidraAddress USA: 0x8009df08
 */
extern const f64 g_dPortalWaveAxialWeight;
/** Fraction subtracted from each accumulated filtered height or velocity.
 * @ghidraAddress USA: 0x8009df10
 */
extern const f64 g_dPortalWaveFilterDamping;

/** Integrate and filter the shared ten-by-ten portal membrane.
 * Every fourth update draws column 4..6, then row 5..7, and injects signed velocity. The half
 * impulses use flat indices row*9+column, row*11+column, centre-1, and centre+1. The first two
 * indices are preserved from the original and are not ordinary adjacent rows.
 * Interior height first increases by velocity; velocity then decreases by updated height times
 * the double-precision restoring scale. Both grids pass through a separate eight-neighbour
 * filter with float rounding after each weighted addition and double-precision final damping.
 * The resulting outer rows and columns are zero. Vertex banks are not modified by this callback.
 * @param simulation Writable complete simulation allocation with finite grid samples.
 * @param previous Previous scene object; unused by this callback.
 * @pre Intermediate floating-point operations remain finite.
 * @ghidraAddress USA: 0x800d704c
 */
void UpdatePortalMembraneWaves(PortalMembraneSimulation *simulation, SceneObject *previous);

#endif
