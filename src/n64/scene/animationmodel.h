#ifndef XG1_ANIMATIONMODEL_H
#define XG1_ANIMATIONMODEL_H

#include "common/animationorientation.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/scene/animationlighting.h"
#include "n64/scene/animationtransform.h"
#include "n64/scene/scenebillboard.h"
#include "n64/scene/scrollingquadpair.h"

enum {
    SCENE_MODEL_FIRST_KIND = 23,
    SCENE_MODEL_RESOURCE_COUNT = 15,
    SCENE_MODEL_TEXTURE_WIPE_KIND = 24,
    SCENE_MODEL_FORWARD_ATTACHMENT_KIND = 26,
    SCENE_MODEL_SPINNING_UP_KIND = 28,
    SCENE_MODEL_UP_ATTACHMENT_KIND = 34,
    SCENE_MODEL_SCROLLING_PAIR_KIND = 36,
    SCENE_MODEL_REFLECTION_KIND = 37,
    SCENE_MODEL_LIGHTING = 1,
    SCENE_MODEL_SPIN_ANGLE_SHIFT = 4,
    SCENE_MODEL_FULL_TURN = 360,
    SCENE_MODEL_WIPE_FIRST_FRAME = 80,
    SCENE_MODEL_WIPE_LAST_FRAME = 106,
    SCENE_MODEL_WIPE_FRACTION_SHIFT = 8,
    SCENE_MODEL_WIPE_FRACTION_ONE = 256,
    SCENE_MODEL_WIPE_COLUMN_MAXIMUM = 255,
    SCENE_MODEL_WIPE_TEXTURE_WIDTH = 256,
    SCENE_MODEL_WIPE_TEXTURE_HEIGHT = 8,
    SCENE_MODEL_WIPE_FIRST_ROW = 1,
    SCENE_MODEL_WIPE_SEGMENT = 6,
    SCENE_MODEL_RESTORE_SEGMENT = 7,
    SCENE_MODEL_COLOR_MAXIMUM = 255
};

/* Original resource titles remain unverified; kind names describe observed rendering. */
typedef struct {
    Gfx *displayList;
    u32 flags;
} SceneAnimationModelResource;

#define SCENE_MODEL_FORWARD_ATTACHMENT_DISTANCE 2880.0
#define SCENE_MODEL_FORWARD_ATTACHMENT_SCALE 100.0
#define SCENE_MODEL_UP_ATTACHMENT_DISTANCE 192.0
#define SCENE_MODEL_UP_ATTACHMENT_SCALE 8.0
#define SCENE_MODEL_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SCENE_MODEL_MAX(a, b) ((a) <= (b) ? (b) : (a))
#define SCENE_MODEL_CC_LIT_TEXTURE TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0
#define SCENE_MODEL_CC_WIPE PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, TEXEL0, 0
#define SCENE_MODEL_CC_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED
#define SCENE_MODEL_RENDER_MODE(secondDenominator)                                                 \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL |                                 \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, secondDenominator))
#define SCENE_MODEL_WIPE_RENDER_MODE                                                               \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL |                    \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/** @ghidraAddress USA: 0x8010db50 */
extern SceneAnimationModelResource g_adSceneAnimationModelResources[SCENE_MODEL_RESOURCE_COUNT];
/** @ghidraAddress USA: 0x8017ae4c */
extern s32 g_nSceneAnimationRenderFrame;
/** @ghidraAddress USA: 0x8017ae38 */
extern RacerCameraState *g_pSceneAnimationViewContext;
/** Reflection eye X coordinate. @ghidraAddress USA: 0x8017aea0 */
extern f32 g_flSceneAnimationReflectionEyeX;
/** Reflection eye Y coordinate. @ghidraAddress USA: 0x8017aea4 */
extern f32 g_flSceneAnimationReflectionEyeY;
/** Reflection eye Z coordinate. @ghidraAddress USA: 0x8017aea8 */
extern f32 g_flSceneAnimationReflectionEyeZ;
/** Reflection up-vector X component. @ghidraAddress USA: 0x8017aeac */
extern f32 g_flSceneAnimationReflectionUpX;
/** Reflection up-vector Y component. @ghidraAddress USA: 0x8017aeb0 */
extern f32 g_flSceneAnimationReflectionUpY;
/** Reflection up-vector Z component. @ghidraAddress USA: 0x8017aeb4 */
extern f32 g_flSceneAnimationReflectionUpZ;
/** Reflection target X coordinate. @ghidraAddress USA: 0x8017aeb8 */
extern f32 g_flSceneAnimationReflectionTargetX;
/** Reflection target Y coordinate. @ghidraAddress USA: 0x8017aebc */
extern f32 g_flSceneAnimationReflectionTargetY;
/** Reflection target Z coordinate. @ghidraAddress USA: 0x8017aec0 */
extern f32 g_flSceneAnimationReflectionTargetZ;

/**
 * Renders the model and any attached billboard for the active animation slot.
 * @ghidraAddress USA: 0x800fa634
 */
void RenderSceneAnimationResourceModel(SceneAnimationSlot *slot);

#endif
