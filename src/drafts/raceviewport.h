#ifndef XG1_RACEVIEWPORT_CANDIDATE_H
#define XG1_RACEVIEWPORT_CANDIDATE_H

#include "../common/raceviewport.h"
#include "graphicsmemory.h"
#include "racerphysics.h"
#include "viewoverlay.h"
#include "weaponrender_types.h"

enum { RACER_CAMERA_LABEL_CAPACITY = 8 };

typedef struct {
    RacerCameraState view;
    f32 eyeVelocity[3];                                      /* +0x24 */
    Mtx projectedView[2];                                    /* +0x30 */
    s32 farClipDistance;                                     /* +0xb0 */
    s32 fogStart;                                            /* +0xb4 */
    s32 fogPlaneIndex;                                       /* +0xb8 */
    u8 fogColor[3];                                          /* +0xbc */
    f32 frameDisplacement[3];                                /* +0xc0 */
    f32 textureDepthOffset;                                  /* +0xcc */
    RacerPhysicsStateCandidate *racer;                       /* +0xd0 */
    u8 racerLabelInView[RACER_CAMERA_LABEL_CAPACITY];        /* +0xd4 */
    u8 racerLabelNear[RACER_CAMERA_LABEL_CAPACITY];          /* +0xdc */
    s32 racerLabelVisibleTicks[RACER_CAMERA_LABEL_CAPACITY]; /* +0xe4 */
    s32 racerLabelHiddenTicks[RACER_CAMERA_LABEL_CAPACITY];  /* +0x104 */
    u8 racerLabelOpacity[RACER_CAMERA_LABEL_CAPACITY];       /* +0x124 */
    u8 unrecoveredLabelTail[8];                              /* +0x12c */
    s32 fogWhiteness;                                        /* +0x134 */
    u8 unrecoveredFieldOfViewState[0xc];                     /* +0x138 */
    f32 speedFieldOfViewScale;                               /* +0x144 */
    TrackPathProbeCandidate pathTracking;                    /* +0x148 */
    u8 unrecoveredCameraTail[4];                             /* +0x1ec */
} RaceViewportCameraCandidate;

typedef struct {
    s32 left;
    s32 top;
    s32 width;
    s32 height;
    f32 projectionScale[2];
    f32 projectionOffset[2];
} RaceViewportRectangleCandidate;

typedef struct {
    s32 origin[3];
    s32 minimum[3];
    s32 maximum[3];
    Gfx *displayList;
} RaceViewportTrackObjectCandidate;

typedef struct {
    u8 unrecoveredLevelHeader[0x18];
    RaceViewportTrackObjectCandidate *objects;
    s32 objectCount;
} RaceViewportLevelCandidate;

/** @ghidraAddress USA: 0x80094b80 */
extern RaceViewportCameraCandidate g_adRaceViewportCameras[];
/** @ghidraAddress USA: 0x801771c8 */
extern RaceViewportRectangleCandidate g_adRaceViewportRectangles[];
/** @ghidraAddress USA: 0x80095690 */
extern s32 g_nViewportMatrixBank;
/** @ghidraAddress USA: 0x801755a4 */
extern s32 g_nSceneMatrixCount;
/** @ghidraAddress USA: 0x8015d730 */
extern Mtx g_adViewportIdentityMatrix;
/** @ghidraAddress USA: 0x8015d770 */
extern Mtx g_adViewportUnscaledProjection[2];
/** @ghidraAddress USA: 0x8016a520 */
extern Gfx *g_pViewportFirstTextureTileCommand;
/** @ghidraAddress USA: 0x80168a8c */
extern Gfx *g_pViewportSecondTextureTileCommand;
/** @ghidraAddress USA: 0x80097480 */
extern Gfx g_adViewportInitialRenderState[];
/** @ghidraAddress USA: 0x80097408 */
extern Gfx g_adViewportTrackRenderState[];
/** @ghidraAddress USA: 0x8016f21c */
extern RaceViewportLevelCandidate *g_pViewportLevel;

/** @ghidraAddress USA: 0x8004c3e0 */
extern const f64 g_dViewportSpeedFieldOfViewScale;
/** @ghidraAddress USA: 0x8004c3e8 */
extern const f32 g_flViewportWideSpeedGain;
/** @ghidraAddress USA: 0x8004c3ec */
extern const f32 g_flViewportWideBaseFieldOfView;
/** @ghidraAddress USA: 0x8004c3f0 */
extern const f32 g_flViewportFixedBaseFieldOfView;
/** @ghidraAddress USA: 0x8004c3f4 */
extern const f32 g_flViewportReducedSpeedGain;
/** @ghidraAddress USA: 0x8004c3f8 */
extern const f32 g_flViewportInvertedFieldOfViewBase;
/** @ghidraAddress USA: 0x8004c3fc */
extern const f32 g_flViewportMaximumFieldOfView;
/** @ghidraAddress USA: 0x8004c400 */
extern const f32 g_flViewportMinimumFieldOfView;
/** @ghidraAddress USA: 0x8004c404 */
extern const f32 g_flViewportWorldScale;
/** @ghidraAddress USA: 0x8004c408 */
extern const f32 g_flViewportNearPlane;
/** @ghidraAddress USA: 0x8004c40c */
extern const f32 g_flViewportProjectionScale;
/** @ghidraAddress USA: 0x8004c418 */
extern const f64 g_dViewportTextureTickScale;
/** @ghidraAddress USA: 0x8004c42c */
extern const f32 g_flViewportHalfFieldOfView;

/** @ghidraAddress USA: 0x801755a0 */
extern s32 g_nViewportReflectionCount;
/** @ghidraAddress USA: 0x80175648 */
extern LookAt g_adViewportReflections[][2];
/** @ghidraAddress USA: 0x80153678 */
extern Gfx g_adViewportRotatingModel[];
/** @ghidraAddress USA: 0x8004c448 */
extern const f64 g_dViewportModelRotationScale;
/** @ghidraAddress USA: 0x8004c450 */
extern const f32 g_flViewportRotatingModelScale;
/** @ghidraAddress USA: 0x8004c454 */
extern const f32 g_flViewportDepthTextureScale;
/** @ghidraAddress USA: 0x8004c45c */
extern const f32 g_flViewportFirstTextureSpeed;
/** @ghidraAddress USA: 0x8004c460 */
extern const f32 g_flViewportSlowTextureDivisor;
/** @ghidraAddress USA: 0x8004c464 */
extern const f32 g_flViewportSecondTextureSpeed;
/** @ghidraAddress USA: 0x8004c468 */
extern const f32 g_flViewportMediumTextureDivisor;
/** @ghidraAddress USA: 0x8004c46c */
extern const f32 g_flViewportThirdTextureSpeed;
/** @ghidraAddress USA: 0x8004c470 */
extern const f32 g_flViewportFastTextureDivisor;
/** @ghidraAddress USA: 0x8004c478 */
extern const f32 g_flViewportCloakingLightDirectionScale;

/** @ghidraAddress USA: 0x80056b40 */
s32 InterpolateIntegersFixed12(s32 first, s32 second, s32 weight);
/** @ghidraAddress USA: 0x8005493c */
void BuildClockwiseEulerZYXRotationMatrix(f32 matrix[4][4], f32 x, f32 y, f32 z);

enum {
    VIEWPORT_OPTION_ROTATING_MODEL = 1,
    VIEWPORT_OPTION_WIDE_FIELD_OF_VIEW = 2,
    VIEWPORT_OPTION_FIXED_FIELD_OF_VIEW = 4,
    VIEWPORT_OPTION_INVERT_FIELD_OF_VIEW = 8,
    VIEWPORT_OPTION_HIDE_RACERS = 0x20,
    VIEWPORT_OPTION_FOG_OVERRIDE = 0x40,
    VIEWPORT_OPTION_POINT_FILTER = 0x80,
    VIEWPORT_OPTION_BILLBOARD_MASK = 0x3000,
    VIEWPORT_OPTION_EXTRA_BILLBOARD = 0x2000,
    VIEWPORT_OPTION_REDUCED_SPEED_FIELD_OF_VIEW = 0x800,
    VIEWPORT_COLOR_MAXIMUM = 255,
    VIEWPORT_FOG_FAR_POSITION = 1000,
    VIEWPORT_TRACK_BOUND_CORNERS = 8,
    VIEWPORT_TEXTURE_HALF_SCALE = 0x8000,
    VIEWPORT_FOG_OVERRIDE_OPACITY = 96,
    VIEWPORT_STANDARD_RACER_MODE = 0,
    VIEWPORT_SECONDARY_RACER_MODE = 1,
    VIEWPORT_SIMPLIFIED_RACER_MODE = 2,
    VIEWPORT_FIRST_PERSON_CAMERA_MODE = 1,
    VIEWPORT_MODEL_PART_COUNT = 3,
    VIEWPORT_ANIMATED_TEXTURE_FRAME_BYTES = 256,
    VIEWPORT_CLOAK_FIXED_WEIGHT_SCALE = 4096,
    VIEWPORT_CLOAK_LIGHT_TILT = 45,
    VIEWPORT_CLOAK_LIGHT_BASE = 127,
    VIEWPORT_CLOAK_VIEWER_OPACITY = 128,
    VIEWPORT_REFLECTION_TEXTURE_SCALE_S = 0x1000,
    VIEWPORT_REFLECTION_TEXTURE_SCALE_T = 0x800,
    VIEWPORT_ANIMATED_TEXTURE_WIDTH = 32,
    VIEWPORT_ANIMATED_TEXTURE_HEIGHT = 16,
    VIEWPORT_ANIMATED_TEXTURE_TILE = 1,
    VIEWPORT_ANIMATED_TEXTURE_PALETTE = 1,
    VIEWPORT_ANIMATED_TEXTURE_TMEM_WORD = 0x80,
    VIEWPORT_ANIMATED_TEXTURE_MASK_S = 5,
    VIEWPORT_ANIMATED_TEXTURE_MASK_T = 4,
    VIEWPORT_SLOW_TEXTURE_SHIFT = -2,
    VIEWPORT_MEDIUM_TEXTURE_SHIFT = -1,
    VIEWPORT_FAST_TEXTURE_SHIFT = 0
};

#define VIEWPORT_CLOAK_DEPTH_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL |                                 \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_MEM, G_BL_0, G_BL_CLR_MEM, G_BL_1))
#define VIEWPORT_CLOAK_COLOR_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_DEC | FORCE_BL |                    \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define VIEWPORT_CC_TEXTURE_REFLECTION TEXEL0, 0, TEXEL1, 0, PRIMITIVE, 0, TEXEL0, 0
#define VIEWPORT_CC_REFLECTION_SHADE SHADE, 0, COMBINED, 0, 0, 0, 0, COMBINED
#define VIEWPORT_CC_TEXTURE_SHADE TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0
#define VIEWPORT_CC_COLOR_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED
#define VIEWPORT_CC_DEPTH_PASS 0, 0, 0, 0, 0, 0, 0, TEXEL0
#define VIEWPORT_CC_CLOAK_COLOR TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0
#define VIEWPORT_OPAQUE_RACER_RENDER_MODE                                                          \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_DST_CLAMP | CVG_X_ALPHA | ALPHA_CVG_SEL |                 \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define VIEWPORT_FOG_OVERRIDE_RENDER_MODE                                                          \
    (AA_EN | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | FORCE_BL |                                        \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_FOG, G_BL_CLR_MEM, G_BL_1MA))
#define VIEWPORT_POINT_FILTER_RENDER_MODE                                                          \
    (Z_CMP | Z_UPD | CVG_DST_FULL | ALPHA_CVG_SEL |                                                \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))

/** @ghidraAddress USA: 0x800fbbd0 */
void RenderAndActivateScheduledSceneAnimations(RaceViewportCameraCandidate *camera);
/** @ghidraAddress USA: 0x8009f690 */
void RenderVisibleSceneObjects(RaceViewportCameraCandidate *camera, s32 bank);
/** @ghidraAddress USA: 0x8006ab30 */
void RenderProjectedRacerLabels(s32 cameraIndex);
/** @ghidraAddress USA: 0x80100488 */
void RenderLensFlaresForView(s32 cameraIndex);
/** @ghidraAddress USA: 0x800f4a74 */
void DrawRacerScreenFlash(s32 racerIndex);
/** @ghidraAddress USA: 0x8005e054 */
void RenderRacerCheatBillboard(RacerPhysicsStateCandidate *racer,
                               RaceViewportCameraCandidate *camera,
                               s32 force);

#endif
