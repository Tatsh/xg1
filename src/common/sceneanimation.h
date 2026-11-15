#ifndef XG1_SCENEANIMATION_H
#define XG1_SCENEANIMATION_H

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

typedef struct SceneAnimationState SceneAnimationState;
typedef struct SceneAnimationData SceneAnimationData;

/* shortcut: fixed header only, extend before allocating, copying, or traversing slots. */
struct SceneAnimationState {
    SceneAnimationData *data;
    u32 frame;
    f32 frameFraction;
    u32 frameCount;
    u32 objectCount;
};

enum { SCENE_ANIMATION_REBUILD_SLOTS = 1 };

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
 * @stub Direct-seek control flow still compiles eight bytes shorter than the ROM.
 * @ghidraAddress USA: 0x800f6558
 */
void SeekSceneAnimationFrame(SceneAnimationState *state, s32 frame, s32 rebuildSlots);

/** @ghidraAddress USA: 0x800f20b0 */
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

/** @ghidraAddress USA: 0x8010d370 */
extern s32 g_nStandaloneAnimationTickDivider;

typedef void (*SceneAnimationBackgroundRenderer)(s32 red, s32 green, s32 blue);

/** @ghidraAddress USA: 0x8010dbd0 */
extern SceneAnimationBackgroundRenderer g_pSceneAnimationBackgroundRenderer;

/** @ghidraAddress USA: 0x8017abfa */
extern u16 g_wStandaloneSceneAnimationStateHandle;

/** @ghidraAddress USA: 0x8017abfc */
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

/** @ghidraAddress USA: 0x800f2058 */
void StopStandaloneSceneAnimationPlayback(void);

/** @ghidraAddress USA: 0x800f8a50 */
void PlaySceneAnimationSoundEvent(s32 identifier, void *animation, u32 parameter, u32 sound);

#endif
