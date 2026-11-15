#ifndef XG1_N64_DRAFTS_SCENEOBJECTLOAD_H
#define XG1_N64_DRAFTS_SCENEOBJECTLOAD_H

#include "n64/drafts/lensflareload.h"
#include "n64/drafts/lensflarerender.h"
#include "n64/drafts/raceinit.h"
#include "n64/drafts/sceneemitterload.h"
#include "n64/drafts/scheduledanimationload.h"
#include "n64/drafts/trackpickupload.h"
#include "n64/drafts/trackportalload.h"
#include "n64/proceduralquadload.h"
#include "n64/swaypropcreate.h"
#include "n64/trackparticleload.h"

/** Scene-stream tags observed in the dispatcher and their constructor behaviour. */
enum {
    SCENE_STREAM_PICKUP = 0,         /*!< Ordinary pickup placement without a reusable-pool slot. */
    SCENE_STREAM_HEAT_BILLBOARD = 1, /*!< Procedural heat-texture billboard. */
    SCENE_STREAM_RACER_START = 2,    /*!< Racer start placement. */
    SCENE_STREAM_PARTICLE_EMITTER = 3,   /*!< Eight-particle scene emitter. */
    SCENE_STREAM_NO_ADVANCE = 4,         /*!< Recognised no-op; repeated reads stall on this tag. */
    SCENE_STREAM_PORTAL_PAIR = 5,        /*!< Linked source and destination portals. */
    SCENE_STREAM_FLARE_GHOSTS = 6,       /*!< Lens flare with ghosts only. */
    SCENE_STREAM_FLARE_HALO_GHOSTS = 7,  /*!< Lens flare with halo and ghosts. */
    SCENE_STREAM_TRACK_FLASH = 8,        /*!< Intermittent track flash. */
    SCENE_STREAM_BILLBOARD = 9,          /*!< Camera-facing scene billboard. */
    SCENE_STREAM_SPRITE_EMITTER = 10,    /*!< Twelve-particle emitter using the default atlas. */
    SCENE_STREAM_FLARE_HALO = 11,        /*!< Lens flare with halo only. */
    SCENE_STREAM_FLARE_SMALL_HALO = 12,  /*!< Lens flare with a small halo. */
    SCENE_STREAM_LIT_EMITTER = 13,       /*!< Continuously enabled lit particle emitter. */
    SCENE_STREAM_ALTERNATE_SPRITES = 14, /*!< Twelve-particle emitter with the alternate atlas. */
    SCENE_STREAM_ROTATING_PROP = 15,     /*!< Prop using rotation instead of bending. */
    SCENE_STREAM_SPINNING_EFFECT = 16,   /*!< Oriented spinning track effect. */
    SCENE_STREAM_TWO_LAYER_DECORATION = 17, /*!< Two-layer scrolling decoration. */
    SCENE_STREAM_SWAYING_PROP = 18,         /*!< Prop with sine-driven bending. */
    SCENE_STREAM_SCROLLING_EFFECT = 19,     /*!< Scrolling track effect. */
    SCENE_STREAM_END = 255, /*!< Terminator verified at the end of the first USA level stream. */
    SCENE_STREAM_ROOT_BYTES = 40, /*!< Full sentinel allocation; the shared view covers 36 bytes. */
    SCENE_STREAM_DEFAULT_ATLAS = 0,   /*!< Default animated sprite material atlas. */
    SCENE_STREAM_ALTERNATE_ATLAS = 1, /*!< Alternate animated sprite material atlas. */
    SCENE_STREAM_ROTATING_MODE = 0,   /*!< Disable prop bending in favour of rotation. */
    SCENE_STREAM_SWAYING_MODE = 1,    /*!< Enable prop bending. */
    SCENE_STREAM_EMITTER_ENABLED = 1  /*!< Initialise the lit emitter for continuous spawning. */
};

/** Initial sentinel flags; the general meaning of the high bit remains unfinished. */
#define SCENE_STREAM_ROOT_FLAGS 0x80000000U

/** Create the shared membrane simulation before stream records are dispatched.
 * @return Zero on successful allocation, minus one on failure; the dispatcher ignores it.
 * @pre Scene allocation and membrane resources are initialised.
 * @ghidraAddress USA: 0x800d6f64
 */
s32 CreateSharedPortalMembraneSimulation(void);
/** Initialise the procedural heat-texture pool used by billboard records.
 * @pre Resource and scene allocators are initialised.
 * @ghidraAddress USA: 0x800b1fcc
 */
void InitializeProceduralHeatTexturePool(void);
/** Initialise reusable pickups for the solo-score setup.
 * @pre Scene allocation and pickup configuration are initialised.
 * @ghidraAddress USA: 0x800a0fb4
 */
void InitializeReusableTrackPickupPool(void);

/** Install a racer start placement from the scene stream.
 * Map the placement subtype to a racer index and convert its integer position and signed
 * direction to float. Invalid subtypes leave racer state unchanged.
 * @param record Readable complete 32-byte start placement.
 * @return The 32-byte advance supplied to the stream dispatcher, including invalid subtypes.
 * @pre A valid subtype maps to an initialized racer entry; racer and track state are ready.
 * @ghidraAddress USA: 0x800a5138
 */
s32 LoadRacerStartPosition(const void *record);
/** Create an intermittent track flash from a scene placement.
 * Suppress allocation for two or more local players. Otherwise allocate an eighty-byte object,
 * install its callbacks, increment the flash identifier, resolve the negated path up-vector,
 * and clear the pulse state. Allocation failure still consumes the placement.
 * @param record Readable complete flash placement, preserved across helper calls.
 * @return Always TRACK_FLASH_RECORD_BYTES.
 * @pre Scene allocation and track path services are initialised. The record and allocation do
 * not overlap, and the path resolver returns a finite up-vector.
 * @ghidraAddress USA: 0x80100920
 */
s32 CreateIntermittentTrackFlash(const RaceMarkerSceneRecordCandidate *record);
/**
 * Allocate and initialise a 164-byte oriented spinning effect from a scene placement.
 * Install update and render callbacks, enable the low two render flags, convert the signed
 * position to float, and normalise the signed direction halfwords. Uniform scale is the
 * unnormalised direction length times 0.02. The up vector is (-X, Z, Y) from the normalised
 * direction. Angle starts at zero; its per-update step is the signed placement size in 16.16
 * units minus five. Copy RGB, clear texture coordinates, and mark the transform cache stale.
 * Only these fields are written; other allocated fields retain their previous contents.
 * @param record Readable complete 32-byte effect placement, preserved through allocation.
 * @return Always 32 bytes, including when allocation fails.
 * @pre Scene allocation is initialised and the direction vector is nonzero. Its squared
 * components and converted size permit finite floating-point results. Source and destination
 * storage do not overlap, and normalization services do not invalidate the placement.
 * @ghidraAddress USA: 0x80103e78
 */
s32 CreateOrientedSpinningTrackEffect(const void *record);
/** Create a decoration with two scrolling texture layers.
 * @param record Readable complete 32-byte decoration placement.
 * @return Always 32 bytes, including allocation failure.
 * @pre Scene allocation and decoration resources are initialised. The record
 * contains three signed integer world coordinates at offsets 8, 12, and 16.
 * @ghidraAddress USA: 0x80104320
 */
s32 CreateTwoLayerScrollingDecoration(const void *record);
/** Allocate a scrolling track effect from one 32-byte placement.
 * The subtype selects geometry directly and one of six colour pairs after subtracting one.
 * Allocation failure still consumes the placement. Initial texture phases are zero, and the
 * render-frame seed is the current frame minus one.
 * @param record Readable complete effect placement with subtype one through six.
 * @return Always 32 bytes, including allocation failure.
 * @pre Scene allocation and effect resources are initialised; source and allocation do not overlap.
 * @ghidraAddress USA: 0x80105838
 */
s32 CreateScrollingTrackEffect(const void *record);

/** Initialise shared horizontal particle drift after a nonnull stream terminates.
 * @pre The game's random generator is initialised.
 * @ghidraAddress USA: 0x800b31f8
 */
void InitializeRandomHorizontalDrift(void);
/** Initialise the shared combat-effect pool after scene loading.
 * @pre The resource allocator is initialised.
 * @ghidraAddress USA: 0x800b4a80
 */
void InitializeCombatEffectPool(void);
/** Clear and initialise pooled racer shots after scene loading.
 * @pre Resource and racer state are initialised.
 * @ghidraAddress USA: 0x800c2588
 */
void ResetPooledRacerShots(void);
/** Initialise the reusable lens-flare pool after scene loading.
 * @pre Scene allocation and the flare registry are initialised.
 * @ghidraAddress USA: 0x80100760
 */
void InitializeReusableLensFlarePool(void);

#endif
