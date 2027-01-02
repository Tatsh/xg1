#ifndef XG1_N64_ORDEREDANIMATION_H
#define XG1_N64_ORDEREDANIMATION_H

/**
 * @file
 * Ordered rendering of scene animation slots and the renderers of their slot kinds.
 */

#include "n64/audio/playlistsound.h"
#include "n64/effect/spinningmesh.h"
#include "n64/frontend/cheatlabel.h"
#include "n64/graphics/layeredimage.h"
#include "n64/scene/animationcamera.h"
#include "n64/scene/animationlighting.h"
#include "n64/scene/multipartmodel.h"
#include "n64/scene/scrollingmesh.h"

/** Sorted slot groups and deferred presentation selections used by animation rendering. */
enum {
    ORDERED_ANIMATION_SKIP_KIND = 0,   /*!< Initial non-rendering slot group. */
    ORDERED_ANIMATION_CAMERA_KIND = 1, /*!< Camera slots applied before lights and models. */
    ORDERED_ANIMATION_TARGET_KIND = 2, /*!< Orientation targets skipped during rendering. */
    ORDERED_ANIMATION_FIRST_LIGHT = 3, /*!< Ambient-light slot kind. */
    ORDERED_ANIMATION_LIGHT_COUNT =
        SCENE_ANIMATION_LIGHT_RECORD_COUNT,   /*!< Ambient and directions. */
    ORDERED_ANIMATION_FIRST_MULTIPART = 11,   /*!< Selected or fixed primary racer-model group. */
    ORDERED_ANIMATION_MULTIPART_COUNT = 11,   /*!< Kind 11 plus ten fixed racer models. */
    ORDERED_ANIMATION_SPINNING_KIND = 22,     /*!< Spinning-mesh slot group. */
    ORDERED_ANIMATION_FIRST_RESOURCE = 23,    /*!< First resource-backed model kind. */
    ORDERED_ANIMATION_RESOURCE_COUNT = 15,    /*!< Resource-backed kinds 23 through 37. */
    ORDERED_ANIMATION_SCROLLING_KIND = 38,    /*!< Scrolling-texture mesh group. */
    ORDERED_ANIMATION_BILLBOARD_KIND = 39,    /*!< Camera-facing billboard group. */
    ORDERED_ANIMATION_EMITTER_KIND = 40,      /*!< Eight-particle emitter group. */
    ORDERED_ANIMATION_DIRECTIONAL_KIND = 41,  /*!< Directional textured-quad group. */
    ORDERED_ANIMATION_FLARE_KIND = 42,        /*!< Lens-flare source group. */
    ORDERED_ANIMATION_LAYERED_SELECTION = 10, /*!< Deferred layered-image presentation. */
    ORDERED_ANIMATION_CHEAT_SELECTION = 11,   /*!< Deferred cheat-code label presentation. */
    ORDERED_ANIMATION_COLOR_MAXIMUM = 255,   /*!< Initial ambient RGB and emitter pass threshold. */
    ORDERED_ANIMATION_TEXTURE_SCALE = 0x8000 /*!< Texture scale in units of 1/65536. */
};

/** Complete 3912-byte animation allocation, including two RSP lighting banks. */
typedef struct {
    ScenePlaylistAnimationPrefixCandidate animation; /*!< Header and twenty-four animation slots. */
    Lights7
        lightSets[SCENE_MATRIX_BANK_COUNT]; /*!< RSP light records for the two graphics banks. */
} SceneAnimationRenderState;

/**
 * Reset render state and consume successive groups from an already sorted slot list.
 * Always append six setup commands, copy the frame, select lighting storage, clear deferred
 * selection and lighting-applied status, and initialise white ambient and black directional lights.
 * Groups progress through kinds 0, 1, 2, 3..10, 11..21, 22, and 23..37. A deferred model causes
 * kind-40 emitters with green below 255 in the remaining suffix to render before the selected
 * special model. Remaining groups are 38, 39, 40, 41, and 42. The deferred emitter prepass tests
 * the slot's green byte, not alpha; the later emitter pass skips green values below 255 while a
 * deferred pointer is nonnull. Unexpected kinds can prevent consumption of the remaining list.
 * @param state Complete writable animation allocation with its header and lighting banks.
 * @param slots Readable list of nonnull complete slot pointers sorted by signed kind.
 * @param count Slot-pointer count; nonpositive values perform setup without reading slots.
 * @pre Graphics command capacity includes setup and every selected renderer. Renderers preserve
 * valid global pointers and slot storage. Slot and selected-model changes made by renderers are
 * observed by later tests; count is a value argument and does not change during the pass.
 * @ghidraAddress USA: 0x800fb15c
 */
void RenderOrderedSceneAnimationSlots(SceneAnimationRenderState *state,
                                      SceneAnimationSlot **slots,
                                      s32 count);

/** Update one intermediate light from a kind-3..10 slot.
 * @param slot Readable complete light slot with finite direction and RGB.
 * @ghidraAddress USA: 0x800f963c
 */
void UpdateSceneAnimationLight(SceneAnimationSlot *slot);
/** Render one animated camera-facing billboard in scene coordinates.
 * Negate and reorder the slot position into the bound billboard, copy the first two scale
 * components and RGB, catch up scene updates to the simulation tick, and render in the
 * current matrix bank. Append the billboard display list between the origin and view
 * projections. The billboard's third scale component and alpha remain unchanged.
 * @param slot Writable complete kind-39 slot with a valid bound billboard and callbacks.
 * @pre Graphics command storage has room for three commands, and the bound object remains
 * valid through update and render callbacks.
 * @ghidraAddress USA: 0x800f8018
 */
void RenderAnimatedCameraFacingBillboard(SceneAnimationSlot *slot);
/**
 * Copy animation fields, catch up simulation, and submit an eight-particle emitter.
 * Position negates XYZ and exchanges Y/Z. Direction doubles forward in double precision and
 * exchanges Y/Z without negation. Scale Y receives slot scale; X/Z also multiply the
 * kind byte divided by 128 in double precision before float conversion. RGB copies directly.
 * Each update increments the slot tick; a remaining lag greater than five jumps to the current
 * simulation tick. The bound pointer, callbacks, counter, and current tick are reread after
 * updates. Render once with detached allocation set to one, then reset that flag to zero.
 * Append origin-projection load, the current bound object's deferred list, and full
 * view-projection load after rendering, observing renderer changes to shared graphics state.
 * @param slot Writable complete kind-40 slot with valid bound emitter resources.
 * @pre Slot, complete emitter, callback targets, camera, matrices, and command storage remain
 * valid and disjoint as required by callbacks. Converted doubles fit float. Callbacks terminate
 * catch-up and preserve valid pointers. Tick arithmetic wraps as 32-bit words before signed
 * comparisons. Graphics command storage has room for three commands after the render callback.
 * Existing unresolved scene and emitter fields remain unfinished.
 * @ghidraAddress USA: 0x800f8194
 */
void RenderAnimatedEightParticleEmitter(SceneAnimationSlot *slot);
/** Copy animation fields, catch up simulation, and submit a directional textured quad.
 * Position negates XYZ and exchanges Y/Z. Forward exchanges Y/Z without negation. Scale Y
 * receives slot scale; X/Z also multiply the kind byte divided by 128 in double
 * precision before float conversion. RGB is copied without alpha modulation.
 * Shared heat simulation updates first, then renders only when its counter was behind.
 * The bound object updates next and always renders with detached allocation temporarily set
 * to one. Each update increments its counter; a remaining lag greater than five jumps to the
 * current simulation tick. Callback changes to pointers, counters, and ticks affect later calls.
 * Finally, append origin-projection load, the bound object's deferred list, and the full
 * view-projection load. Detached allocation is reset to zero, regardless of its initial value.
 * @param slot Writable complete kind-41 slot with valid bound quad resources and callbacks.
 * @pre Slot, quad, camera, matrices, globals, and command storage satisfy their helper bounds.
 * Shared heat resources are valid when their counter is behind. Callbacks preserve valid
 * pointers and terminate catch-up loops. Slot and object storage are disjoint; copied doubles
 * permit representable float conversion. Existing unrecovered quad words remain unfinished.
 * @ghidraAddress USA: 0x800f8390
 */
void RenderAnimatedDirectionalTexturedQuad(SceneAnimationSlot *slot);
/** Copy animation position and RGB into a lens-flare source, catch up simulation, and render it.
 * Position negates XYZ and exchanges Y/Z. Each late update advances the slot tick; lag
 * greater than five jumps to the current tick. A slot scale below 0.95 sets the first
 * view's occlusion byte, otherwise it clears it. Render with detached allocation set
 * to one and reset that flag to zero after the callback.
 * @param slot Writable complete kind-42 slot with valid bound flare resources.
 * @pre The bound source and callbacks remain valid through update and render calls;
 * callbacks terminate catch-up and preserve the required scene globals.
 * @ghidraAddress USA: 0x800f8620
 */
void RenderAnimatedLensFlareSource(SceneAnimationSlot *slot);

#endif
