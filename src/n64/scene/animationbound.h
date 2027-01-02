#ifndef XG1_N64_ANIMATIONBOUND_H
#define XG1_N64_ANIMATIONBOUND_H

/**
 * @file
 * Placement templates and the constructor of scene objects bound to animation slots.
 */

#include "common/animationorientation.h"
#include "n64/race/raceinit.h"
#include "n64/scene/sceneemitterload.h"

/** Animation kinds with detached scene objects and their initialisation parameters. */
enum {
    ANIMATION_BOUND_RESOURCE_BILLBOARD = 26,  /*!< Resource-backed kind using a billboard. */
    ANIMATION_BOUND_ALTERNATE_BILLBOARD = 34, /*!< Alternate resource kind using a billboard. */
    ANIMATION_BOUND_BILLBOARD = 39,           /*!< Camera-facing scene billboard. */
    ANIMATION_BOUND_EMITTER = 40,             /*!< Eight-particle scene emitter. */
    ANIMATION_BOUND_DIRECTIONAL_QUAD = 41,    /*!< Procedural-texture directional quad. */
    ANIMATION_BOUND_FLARE = 42,               /*!< Lens-flare source with ghosts only. */
    ANIMATION_BOUND_TEXTURE_BASE = 5,         /*!< Add the slot artwork byte before u8 narrowing. */
    ANIMATION_BOUND_EMITTER_LEAD_TICKS = 60,  /*!< Subtracted from the captured simulation tick. */
    ANIMATION_BOUND_EMITTER_WARMUP = 512      /*!< Direct emitter updates before returning. */
};

/**
 * Complete 32-byte scene-placement storage with the two existing interpreted record views.
 * Procedural-quad and flare templates are copied verbatim through this storage, without
 * interpreting their kind-specific parameters as billboard or emitter fields. Existing unread
 * serialised ranges remain unfinished; this union does not establish their meanings or padding.
 */
typedef union {
    RaceMarkerSceneRecordCandidate billboard; /*!< Interpreted view for kind-nine placements. */
    SceneParticleEmitterRecord emitter;       /*!< Interpreted view for kind-three placements. */
} SceneAnimationBoundPlacement;

/** Zero signed extent vector used before later animation rendering supplies scale.
 * @ghidraAddress USA: 0x8009eca0
 */
extern const RaceMarkerExtentCandidate g_adAnimationBillboardInitialExtents[1];
/** Zero signed position vector used before later animation rendering supplies position.
 * @ghidraAddress USA: 0x8009eca8
 */
extern const RaceMarkerPositionCandidate g_adAnimationBillboardInitialPositions[1];
/** Kind-three emitter placement with direction (0,1,0), size 65,536, and zero drift.
 * @ghidraAddress USA: 0x8009ecb4
 */
extern const SceneAnimationBoundPlacement g_adAnimationEmitterPlacement[1];
/** Kind-one procedural-quad placement with direction (0,0,256), size 65,536, and style zero.
 * @ghidraAddress USA: 0x8009ece0
 */
extern const SceneAnimationBoundPlacement g_adAnimationDirectionalPlacement[1];
/** Kind-six lens-flare placement with zero position and all remaining template bytes zero.
 * @ghidraAddress USA: 0x8009ed08
 */
extern const SceneAnimationBoundPlacement g_adAnimationFlarePlacement[1];

/**
 * Create the detached scene object selected by an animation kind when allocation is requested.
 * A zero request or an unsupported kind returns without accessing the slot. Billboard kinds
 * 26, 34, and 39 prepare a zeroed placement, selecting the slot artwork byte plus five narrowed
 * to u8. Kind 40 copies the emitter template, binds the allocator's published object, captures
 * the post-loader simulation tick minus sixty, and performs 512 updates with null previous
 * objects. Each update rereads the current bound pointer and its callback. Kind 41 uses the
 * procedural-quad template; kind 42 uses the flare template with the ghosts-only kind and no
 * caller registry. Other created kinds bind the published object and post-loader tick.
 * Detached allocation is enabled before each loader and cleared afterwards, rather than
 * restoring its previous value. Loader return registers are ignored.
 * @param kind Animation kind, normally the descriptor's unsigned halfword promoted to s32.
 * @param slot Writable complete animation slot; unused for a zero request or unsupported kind.
 * @param allocate Nonzero creates a new binding; zero preserves a reused binding.
 * @pre Required loaders and scene allocation are initialised. Emitter allocation must succeed,
 * and each bound emitter callback remains callable for all warm-up updates. Billboard, quad,
 * and flare allocation failures propagate the allocator's published pointer without a check.
 * Simulation tick minus sixty fits s32 for emitter creation. Inherited record ranges remain
 * explicitly unfinished. Loader and updater changes to shared state follow original read order.
 * @ghidraAddress USA: 0x800f8770
 */
void CreateSceneAnimationBoundObject(s32 kind, SceneAnimationSlot *slot, s32 allocate);

#endif
