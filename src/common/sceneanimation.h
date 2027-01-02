#ifndef XG1_SCENEANIMATION_H
#define XG1_SCENEANIMATION_H

/**
 * @file
 * Scene animation playback state, frame seeking and advancing, slot drawing, and the standalone
 * animation player.
 */

#include "ultratypes.h"

/** Load standalone scene animation state and its selected animation resource.
 * Loads presentation resources, allocates and resets a complete render-state buffer, then
 * initialises it from the selected movable data resource. The data handle is reread after state
 * reset, allowing that service to replace it. This routine does not check allocation
 * or resource-loading failures before passing the resulting pointers to the animation services.
 * @param resourceIndex Animation data resource index in the current archive.
 * @pre Movable-resource and presentation services are initialised, and both allocations succeed.
 * @ghidraAddress USA: 0x800f1fd4
 */
void LoadMenuSceneAnimation(u32 resourceIndex);

/** Playback header of an animation owner; see struct SceneAnimationState. */
typedef struct SceneAnimationState SceneAnimationState;
/** Relocated animation resource; its layout is incomplete and the type is opaque. */
typedef struct SceneAnimationData SceneAnimationData;

/* shortcut: fixed header only, extend before allocating, copying, or traversing slots. */
/** Playback header at the start of an animation owner.
 * The twenty-four animation slots follow the header in the full owner allocation. This
 * declaration is an incomplete prefix and must not be used to allocate, copy, or stride owners.
 */
struct SceneAnimationState {
    SceneAnimationData *data; /*!< Animation resource that slot rebuilds read. */
    u32 frame;                /*!< Current integer frame. */
    f32 frameFraction;        /*!< Progress toward the next frame, from zero to below one. */
    u32 frameCount;  /*!< Number of frames, read from resource offset 12 when slots rebuild. */
    u32 objectCount; /*!< Number of slot descriptors, read from resource offset 8. */
};

/** Seek modes of SeekSceneAnimationFrame. */
enum {
    SCENE_ANIMATION_REBUILD_SLOTS = 1 /*!< Rebuild every slot from the resource before seeking. */
};

/** One full frame of fractional animation progress.
 * @ghidraAddress USA: 0x8009eb50
 */
extern const f32 g_flSceneAnimationFrameFractionUnit;

/** Advance playback, sound keys, and position interpolation for all 24 slots.
 * Advance only while the current frame precedes the final frame. A fractional sum at or above
 * one increments the integer frame once and resets the fraction to zero. Active slots dispatch
 * their current scalar-key sound only at an exact frame boundary, then interpolate toward the
 * next frame clamped to the final frame. Inactive assigned slots increment their idle counter.
 * @param state Writable animation owner prefix with twenty-four complete slots following it.
 * @param frames Fractional frames to add; the original routine does not clamp this argument.
 * @pre The owner contains all slots and their referenced key arrays, and frameCount is positive.
 * @ghidraAddress USA: 0x800f669c
 */
void AdvanceSceneAnimationState(SceneAnimationState *state, f32 frames);

/** Seek to a frame, optionally rebuilding all animation slots from the resource.
 * Rebuild mode clears the slots and advances one frame at a time. Direct mode positions
 * one frame before the requested frame and advances once, clamping past the last frame.
 * @param state Complete writable animation owner with twenty-four slots.
 * @param frame Desired nonnegative frame index.
 * @param rebuildSlots Nonzero to reconstruct slots from the animation resource.
 * @pre The data pointer is valid when rebuilding, and the owner contains all slots.
 * @ghidraAddress USA: 0x800f6558
 */
void SeekSceneAnimationFrame(SceneAnimationState *state, s32 frame, s32 rebuildSlots);

/** Advance the standalone animation by one frame and loop it from the start.
 * At the final frame, seek to frame zero with slot rebuilding. Every second call increments the
 * shared simulation tick.
 * @ghidraAddress USA: 0x800f20b0
 */
void UpdateStandaloneSceneAnimationPlayback(void);

/** Render the active standalone animation and restore the menu display-list state.
 * Rendering temporarily disables scene-emitter depth comparison, then appends a pipe sync,
 * orthographic projection, identity modelview, and texture and dither state commands.
 * The shared render frame counter advances after the display-list commands.
 * @pre The state handle resolves to a full animation render state and the graphics command
 * buffer has room for nine commands.
 * @ghidraAddress USA: 0x800f2148
 */
void RenderStandaloneSceneAnimationPlayback(void);

/** Count of standalone playback updates since the last simulation tick, zero or one.
 * @ghidraAddress USA: 0x8010d370
 */
extern s32 g_nStandaloneAnimationTickDivider;

/** Background drawing callback of a camera slot.
 * @param red Red component of the slot colour.
 * @param green Green component of the slot colour.
 * @param blue Blue component of the slot colour.
 */
typedef void (*SceneAnimationBackgroundRenderer)(s32 red, s32 green, s32 blue);

/** Background renderer that camera slots call with their colour, or null for no background.
 * @ghidraAddress USA: 0x8010dbd0
 */
extern SceneAnimationBackgroundRenderer g_pSceneAnimationBackgroundRenderer;

/** Movable resource handle of the standalone animation owner allocation.
 * @ghidraAddress USA: 0x8017abfa
 */
extern u16 g_wStandaloneSceneAnimationStateHandle;

/** Movable resource handle of the standalone animation data resource.
 * @ghidraAddress USA: 0x8017abfc
 */
extern u16 g_wStandaloneSceneAnimationDataHandle;

/** Release every assigned animation slot kind in a complete render-state allocation.
 * Each nonnegative kind is passed to the reuse-cleanup hook with release enabled, then set to
 * the unassigned sentinel. Slots with negative kinds remain unchanged.
 * @param state Writable animation state with twenty-four complete slots following its header.
 * @pre The state allocation includes all twenty-four slots.
 * @ghidraAddress USA: 0x800f7408
 */
void ReleaseSceneAnimationSlotKinds(SceneAnimationState *state);

/** Update active animation slots, sort orientation-enabled slots by kind, and render them.
 * Camera slots use the first active kind-two slot as an orientation target. Each active slot
 * receives the current frame, the next frame clamped to the final frame, and frame fraction.
 * Only slots with orientation enabled are rendered; their pointers are sorted by signed kind.
 * @param state Prefix of a complete SceneAnimationRenderState allocation.
 * @pre The owner includes twenty-four complete slots and render-light storage. Active slot
 * keys and rendered objects are valid for their update and rendering callbacks.
 * @ghidraAddress USA: 0x800f7254
 */
void UpdateAndDrawSceneAnimationSlots(SceneAnimationState *state);

/** Release the slot kinds of the standalone animation and free both of its resource handles.
 * @ghidraAddress USA: 0x800f2058
 */
void StopStandaloneSceneAnimationPlayback(void);

/** Queue the sound of a scalar key as a sound effect.
 * The effect uses pitch multiplier 1.0, volume 0x10000 in 16.16 fixed point, pan 0x40, and no
 * effects mix.
 * @param identifier Kind of the slot; unused.
 * @param animation Slot whose scalar key supplied the sound; unused.
 * @param parameter Sound parameter of the key; unused.
 * @param sound Sound identifier plus one, or zero for no sound.
 * @ghidraAddress USA: 0x800f8a50
 */
void PlaySceneAnimationSoundEvent(s32 identifier, void *animation, u32 parameter, u32 sound);

#endif
