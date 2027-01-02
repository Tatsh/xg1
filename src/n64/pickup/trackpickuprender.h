#ifndef XG1_N64_TRACKPICKUPRENDER_H
#define XG1_N64_TRACKPICKUPRENDER_H

/**
 * @file
 * Display lists, lighting slots, and combiner modes of the track pickup renderer.
 */

#include "n64/graphics/matrix.h"
#include "n64/pickup/trackpickupupdate.h"
#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"

/** Lighting slots, halo texture tile, and primitive-colour components. */
enum {
    PICKUP_RENDER_LIGHT_COUNT = 2,   /*!< Directional lights loaded before an ordinary model. */
    PICKUP_RENDER_FIRST_LIGHT = 1,   /*!< RSP slot for the first directional light. */
    PICKUP_RENDER_SECOND_LIGHT = 2,  /*!< RSP slot for the second directional light. */
    PICKUP_RENDER_AMBIENT_LIGHT = 3, /*!< RSP ambient slot following both directional lights. */
    PICKUP_RENDER_SCROLL_TILE = 1,   /*!< Halo texture tile receiving the negative half scroll. */
    PICKUP_RENDER_COLOR_MAX = 255    /*!< Red for boosts, green otherwise; halo alpha is zero. */
};

/** Local upward translation applied to the cached ordinary model, in world units. */
#define PICKUP_RENDER_MODEL_HEIGHT 100.0f
/** Unit scale on both horizontal axes of the halo. */
#define PICKUP_RENDER_HALO_WIDTH 1.0f
/** Multiply interpolated lighting colour by primitive colour; force first-cycle alpha to one. */
#define PICKUP_RENDER_CC_SHADED_PRIMITIVE SHADE, 0, PRIMITIVE, 0, 0, 0, 0, 1
/** Use environment colour during collected shrink; force first-cycle alpha to one. */
#define PICKUP_RENDER_CC_ENVIRONMENT 0, 0, 0, ENVIRONMENT, 0, 0, 0, 1
/** Forward the preceding colour and alpha through the second cycle. */
#define PICKUP_RENDER_CC_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED

/**
 * Twelve-command ordinary pickup material, including its terminator.
 * @ghidraAddress USA: 0x80106418
 */
extern Gfx g_adTrackPickupModelSetup[12];
/**
 * Fifteen-command halo texture setup, including its terminator.
 * @ghidraAddress USA: 0x80106478
 */
extern Gfx g_adTrackPickupHaloTextures[15];
/**
 * Fourteen-command halo material and geometry list, including its terminator.
 * @ghidraAddress USA: 0x801064f0
 */
extern Gfx g_adTrackPickupHaloQuad[14];

/**
 * Draw an ordinary pickup model immediately and generate its deferred halo list.
 * Waiting and dormant phases emit only an alternate end command. Boosts skip model rendering.
 * Ordinary models load two lights and ambient, refresh cached rotation/scale once per matching
 * frame value, orient along the surface target, and translate relative to the camera. Collected
 * shrink uses environment colour; other visible phases use shaded primitive colour.
 * Every active category builds a horizontal camera-facing halo with scale (1,object scale,1).
 * Tile one receives arithmetic negative-half texture scroll and zero lower-right coordinates.
 * Boost halo primitive colour is red; other categories use green. Primitive alpha is zero.
 * The cache compares a sign-extended s16 against the full render-frame counter. A stored frame
 * whose sign extension differs from the counter refreshes on every call, including other views.
 * @param camera Readable camera eye coordinates; other camera fields are unused.
 * @param sceneObject Writable complete 248-byte pickup with valid model and orientation state.
 * @param bufferIndex Matrix bank, zero or one.
 * @pre Main storage has room for nine commands and alternate storage for six commands. The scene
 * matrix pool has two free pairs for ordinary pickups or one for boosts. Cached transforms are
 * valid on cache hits. Matrix inputs permit finite fixed-point conversion. Existing unresolved
 * object storage is preserved and remains unfinished reconstruction.
 * @ghidraAddress USA: 0x800a0a9c
 */
void RenderTrackPickup(const RacerCameraState *camera, SceneObject *sceneObject, s32 bufferIndex);

#endif
