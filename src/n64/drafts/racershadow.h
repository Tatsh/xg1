#ifndef XG1_RACERSHADOW_DRAFT_H
#define XG1_RACERSHADOW_DRAFT_H

#include "graphicsmemory.h"
#include "matrix.h"
#include "presentation.h"
#include "raceviewport.h"
#include "weaponupdate.h"

enum {
    RACER_SHADOW_STABLE_CONTACT_FRAMES = 10,
    RACER_SHADOW_CONTACT_OPACITY = 128,
    RACER_SHADOW_TRANSPARENCY_MAXIMUM = 255,
    RACER_SHADOW_CULL_MARGIN = 500,
    RACER_SHADOW_TEXTURE_WIDTH = 16,
    RACER_SHADOW_TEXTURE_HEIGHT = 64,
    RACER_SHADOW_TEXTURE_MASK_S = 4,
    RACER_SHADOW_TEXTURE_MASK_T = 6,
    RACER_SHADOW_SETUP_COMMANDS = 18
};

typedef struct {
    f32 values[3];
} RacerShadowVector;

/* The 0xac-byte allocation is proven; two inherited ranges remain unfinished. */
typedef struct {
    SceneObject scene;
    RacerShadowVector position;
    Gfx *displayListStart;
    u32 flags;
    u8 unrecoveredSceneState[4]; /* +0x24 */
    RacerShadowVector normal;
    u8 unrecoveredStateBeforeTransform[0x14]; /* +0x34 */
    f32 orientation[4][4];
    RacerPhysicsStateCandidate *racer;
    RacerShadowVector forwardDirection;
    s32 enabled;
    s32 remainingDelayTicks;
    u8 color[4];
    u8 *texture;
    u32 cachedRenderFrame;
} RacerProjectedShadow;

/** @ghidraAddress USA: 0x8009dd18 */
#define RACER_SHADOW_PROBE_DISTANCE 768.0f
/** @ghidraAddress USA: 0x8009dd20 */
#define RACER_SHADOW_DISTANCE_FADE 0.25
/** @ghidraAddress USA: 0x8009dd28 */
#define RACER_SHADOW_MAXIMUM_OPACITY 128.0f
/** @ghidraAddress USA: 0x8009dd30 */
#define RACER_SHADOW_CONTACT_HEIGHT_SCALE 0.5
/** @ghidraAddress USA: 0x8009dd38 */
#define RACER_SHADOW_SURFACE_OFFSET 5.0
/** @ghidraAddress USA: 0x8009dd40 */
#define RACER_SHADOW_ZERO_DIRECTION_COSINE 1.0f
/** @ghidraAddress USA: 0x8009dd44 */
#define RACER_SHADOW_PARALLEL_COSINE 1.0f
/** @ghidraAddress USA: 0x8009dd48 */
#define RACER_SHADOW_ANTIPARALLEL_COSINE -1.0f

/** @ghidraAddress USA: 0x8010acc8 */
extern Gfx g_adRacerShadowSetup[RACER_SHADOW_SETUP_COMMANDS];

/** @ghidraAddress USA: 0x800d3ff0 */
s32 CreateRacerProjectedShadow(RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x800d40f8 */
void UpdateRacerShadowTracking(RacerProjectedShadow *object, SceneObject *previous);

/**
 * @stub
 * Exact instruction matching and inherited scene storage remain unfinished.
 * @ghidraAddress USA: 0x800d4174
 */
void RenderRacerProjectedShadow(RaceViewportCameraCandidate *camera,
                                RacerProjectedShadow *object,
                                s32 bufferIndex);

#endif
