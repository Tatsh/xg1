#ifndef XG1_N64_ANIMATIONCAMERA_H
#define XG1_N64_ANIMATIONCAMERA_H

/**
 * @file
 * Projection constants, camera state, and application of scene animation camera slots.
 */

#include "n64/scene/animationmodel.h"

/** Animation-camera clipping, fog, and colour limits. */
enum {
    ANIMATION_CAMERA_FAR_CLIP = 65536, /*!< Scene camera far-clip metadata in world units. */
    ANIMATION_CAMERA_FOG_BASE = 996,   /*!< Fog onset before the slot byte is subtracted. */
    ANIMATION_CAMERA_FOG_END = 1000,   /*!< Normalised far fog endpoint. */
    ANIMATION_CAMERA_ALPHA = 255       /*!< Opaque fog colour. */
};

/** Scale multiplier converting slot scale to vertical field of view in degrees. */
#define ANIMATION_CAMERA_FIELD_OF_VIEW 33.0
/** Perspective aspect ratio. */
#define ANIMATION_CAMERA_ASPECT 1.33f
/** Perspective near clipping plane in world units. */
#define ANIMATION_CAMERA_NEAR 160.0f
/** Perspective far clipping plane in world units, distinct from camera metadata. */
#define ANIMATION_CAMERA_FAR 20000.0f
/** Perspective matrix scale factor. */
#define ANIMATION_CAMERA_PROJECTION_SCALE 1.0f

/**
 * Complete camera record used by local-coordinate animation rendering. Existing unresolved
 * interior camera fields are not initialised or interpreted by this routine.
 * @ghidraAddress USA: 0x8017ac48
 */
extern RaceViewportCameraCandidate g_sSceneAnimationCamera;
/** View-projection matrix for the active graphics bank, including eye translation.
 * @ghidraAddress USA: 0x8017ae3c
 */
extern Mtx *g_pSceneAnimationViewProjection;
/** View-projection matrix with the eye at the origin, for direction-only transforms.
 * @ghidraAddress USA: 0x8017ae40
 */
extern Mtx *g_pSceneAnimationOriginProjection;

/**
 * Activate a local-coordinate animation camera and append projection and fog commands.
 * Returns without side effects when world-coordinate animation rendering is enabled. An
 * optional background renderer receives slot RGB before camera state changes, followed by
 * pipe synchronisation and two-cycle rendering. Reflection
 * vectors use animation coordinates. Scene eye/target vectors negate all components and
 * exchange Y/Z; the scene up vector exchanges Y/Z. Perspective uses scale times 33
 * degrees, aspect 1.33, near 160, and far 20000. Two matrix pairs are consumed, and the
 * origin-eye result is copied to the camera's active graphics-bank matrix. Fog onset is
 * 996 minus the slot adjustment byte; fog colour is opaque slot RGB.
 * @param slot Readable complete animation camera slot with finite, nondegenerate view vectors.
 * @pre The active graphics bank is zero or one. The matrix pool has two available pairs, and
 * the display-list buffer has room for four commands plus two when a background callback is
 * installed. Matrix conversions fit signed 16.16. Background callbacks preserve valid global
 * graphics state and the slot remains readable during the call.
 * @ghidraAddress USA: 0x800f9104
 */
void ApplySceneAnimationCamera(SceneAnimationSlot *slot);

#endif
