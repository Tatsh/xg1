#ifndef XG1_N64_DRAFTS_SCENEOBJECTLOAD_H
#define XG1_N64_DRAFTS_SCENEOBJECTLOAD_H

#include "n64/drafts/lensflarerender.h"
#include "n64/drafts/raceinit.h"
#include "n64/drafts/scheduledanimationload.h"
#include "n64/drafts/trackpickupload.h"
#include "n64/drafts/trackportalload.h"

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

/** Load a procedural heat billboard from its scene placement.
 * @param record Readable complete placement with its constructor-specific payload.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Heat-texture and scene pools are initialised.
 * @ghidraAddress USA: 0x800b1768
 */
s32 LoadProceduralTextureBillboard(const void *record);
/** Install a racer start placement from the scene stream.
 * @param record Readable complete start placement.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Racer and track state are initialised.
 * @ghidraAddress USA: 0x800a5138
 */
s32 LoadRacerStartPosition(const void *record);
/** Load the eight-particle emitter described by a placement.
 * @param record Readable complete emitter placement.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Scene allocation and effect resources are initialised.
 * @ghidraAddress USA: 0x800b2508
 */
s32 LoadSceneParticleEmitter(const void *record);
/** Create an intermittent track flash from its placement.
 * @param record Readable complete flash placement.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Scene allocation and track path services are initialised.
 * @ghidraAddress USA: 0x80100920
 */
s32 CreateIntermittentTrackFlash(const void *record);
/** Create a lens-flare source and optionally publish it in a caller array.
 * @param record Readable complete placement with position and colour.
 * @param kind One of the LENS_FLARE rendering kinds.
 * @param sources Optional writable pointer array for the new source.
 * @param slot Valid sources index when sources is nonnull; otherwise unused.
 * @return Byte advance supplied to the stream dispatcher, including allocation failure.
 * @pre Source registry and scene allocation are initialised.
 * @ghidraAddress USA: 0x800fefb8
 */
s32 LoadSceneLensFlareSource(const void *record, s32 kind, LensFlareSource **sources, s32 slot);
/** Create a twelve-particle animated sprite emitter.
 * @param record Readable complete placement with direction, dimensions, and emission data.
 * @param alternateAtlas Zero selects the default atlas; nonzero selects the alternate atlas.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Scene allocation, track paths, and sprite resources are initialised.
 * @ghidraAddress USA: 0x80101d70
 */
s32 LoadTrackTwelveParticleEmitter(const void *record, s32 alternateAtlas);
/** Create an oriented spinning scene effect.
 * @param record Readable complete effect placement.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Scene allocation and effect resources are initialised.
 * @ghidraAddress USA: 0x80103e78
 */
s32 CreateOrientedSpinningTrackEffect(const void *record);
/** Create a decoration with two scrolling texture layers.
 * @param record Readable complete decoration placement.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Scene allocation and decoration resources are initialised.
 * @ghidraAddress USA: 0x80104320
 */
s32 CreateTwoLayerScrollingDecoration(const void *record);
/** Create a track prop in rotating or bending mode.
 * @param record Readable complete prop placement with an axial direction.
 * @param swayEnabled Zero selects rotation; nonzero enables sine-driven bending.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Scene allocation, track path, and prop resources are initialised.
 * @ghidraAddress USA: 0x80103410
 */
s32 CreateSwayingTrackProp(const void *record, s32 swayEnabled);
/** Create a scrolling track effect from its placement.
 * @param record Readable complete effect placement.
 * @return Byte advance supplied to the stream dispatcher.
 * @pre Scene allocation and effect resources are initialised.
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
