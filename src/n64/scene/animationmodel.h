#ifndef XG1_ANIMATIONMODEL_H
#define XG1_ANIMATIONMODEL_H

/**
 * @file
 * Resource model table, reflection view, and the renderer of resource-model animation slots.
 */

#include "common/animationorientation.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/scene/animationlighting.h"
#include "n64/scene/animationtransform.h"
#include "n64/scene/scenebillboard.h"
#include "n64/scene/scrollingquadpair.h"

/**
 * Resource-model slot kinds, spin and texture-wipe arithmetic, display-list segments, and flags.
 * Original resource names remain unverified; kind names describe the observed rendering.
 */
enum {
    SCENE_MODEL_FIRST_KIND = 23,              /*!< Slot kind of resource model zero. */
    SCENE_MODEL_RESOURCE_COUNT = 15,          /*!< Resource models, kinds 23 through 37. */
    SCENE_MODEL_TEXTURE_WIPE_KIND = 24,       /*!< Kind drawn with a frame-timed texture wipe. */
    SCENE_MODEL_FORWARD_ATTACHMENT_KIND = 26, /*!< Kind placing a black billboard forward. */
    SCENE_MODEL_SPINNING_UP_KIND = 28,        /*!< Kind rotating its up vector about forward. */
    SCENE_MODEL_UP_ATTACHMENT_KIND = 34,      /*!< Kind placing a white billboard along up. */
    SCENE_MODEL_SCROLLING_PAIR_KIND = 36,     /*!< Kind followed by the scrolling quad pair. */
    SCENE_MODEL_REFLECTION_KIND = 37,         /*!< Kind drawn with a reflection record. */
    SCENE_MODEL_LIGHTING = 1,                 /*!< Resource flag enabling RSP lighting. */
    SCENE_MODEL_SPIN_ANGLE_SHIFT = 4,         /*!< Spin degrees are the tick times 16. */
    SCENE_MODEL_FULL_TURN = 360,              /*!< Degrees per spin turn. */
    SCENE_MODEL_WIPE_FIRST_FRAME = 80,        /*!< Render frame at which the wipe starts. */
    SCENE_MODEL_WIPE_LAST_FRAME = 106,        /*!< Render frame at which the wipe ends. */
    SCENE_MODEL_WIPE_FRACTION_SHIFT = 8,      /*!< Wipe progress scale, 256 per wipe. */
    SCENE_MODEL_WIPE_FRACTION_ONE = 256,      /*!< Wipe column before the wipe starts. */
    SCENE_MODEL_WIPE_COLUMN_MAXIMUM = 255,    /*!< Largest wipe tile S origin in texels. */
    SCENE_MODEL_WIPE_TEXTURE_WIDTH = 256,     /*!< Wipe tile width in texels. */
    SCENE_MODEL_WIPE_TEXTURE_HEIGHT = 8,      /*!< Wipe tile height in texels. */
    SCENE_MODEL_WIPE_FIRST_ROW = 1,           /*!< Wipe tile T origin in texels. */
    SCENE_MODEL_WIPE_SEGMENT = 6,             /*!< Segment bound to the wipe material list. */
    SCENE_MODEL_RESTORE_SEGMENT = 7,          /*!< Segment bound to the restoring material list. */
    SCENE_MODEL_COLOR_MAXIMUM = 255           /*!< Largest colour and alpha channel value. */
};

/** Display list and flags of one resource model. */
typedef struct {
    Gfx *displayList; /*!< Relocated model list, or null when the presentation omits it. */
    u32 flags;        /*!< Resource flags; SCENE_MODEL_LIGHTING enables lighting. */
} SceneAnimationModelResource;

/** Forward billboard distance per unit of slot scale. */
#define SCENE_MODEL_FORWARD_ATTACHMENT_DISTANCE 2880.0
/** Forward billboard X and Y scale per unit of slot scale. */
#define SCENE_MODEL_FORWARD_ATTACHMENT_SCALE 100.0
/** Up billboard distance per unit of slot scale. */
#define SCENE_MODEL_UP_ATTACHMENT_DISTANCE 192.0
/** Up billboard X and Y scale per unit of slot scale. */
#define SCENE_MODEL_UP_ATTACHMENT_SCALE 8.0
/**
 * Lesser of two values.
 * @param a First value, evaluated again when it is the result.
 * @param b Second value, evaluated again when it is the result.
 */
#define SCENE_MODEL_MIN(a, b) ((a) < (b) ? (a) : (b))
/**
 * Greater of two values, the second when they are equal.
 * @param a First value, evaluated again when it is the result.
 * @param b Second value, evaluated again when it is the result.
 */
#define SCENE_MODEL_MAX(a, b) ((a) <= (b) ? (b) : (a))
/** Combiner modulating texture colour by shade, with texture alpha. */
#define SCENE_MODEL_CC_LIT_TEXTURE TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0
/** Combiner of the wipe, primitive colour by shade and primitive alpha by texture. */
#define SCENE_MODEL_CC_WIPE PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, TEXEL0, 0
/** Second-cycle combiner passing the first cycle through. */
#define SCENE_MODEL_CC_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED
/**
 * Fogged, antialiased, depth-updating opaque render mode of resource models.
 * @param secondDenominator Blender memory factor of the second cycle.
 */
#define SCENE_MODEL_RENDER_MODE(secondDenominator)                                                 \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL |                                 \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, secondDenominator))
/** Translucent depth-compared render mode of the texture wipe. */
#define SCENE_MODEL_WIPE_RENDER_MODE                                                               \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL |                    \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/**
 * Resource models of kinds 23 through 37, cleared and filled by presentation loading.
 * @ghidraAddress USA: 0x8010db50
 */
extern SceneAnimationModelResource g_adSceneAnimationModelResources[SCENE_MODEL_RESOURCE_COUNT];
/**
 * Animation frame of the ordered animation being drawn, used for the texture wipe.
 * @ghidraAddress USA: 0x8017ae4c
 */
extern s32 g_nSceneAnimationRenderFrame;
/**
 * Camera passed to the render callbacks of objects bound to animation slots.
 * @ghidraAddress USA: 0x8017ae38
 */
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
 * Kinds outside 23 through 37 and missing models are not drawn. Kind 28 first rotates its up
 * vector about forward by 16 degrees per tick. A rejected model transform ends the call. Kind 24
 * binds segments six and seven to wipe and restore materials, the wipe column sliding from 256
 * to zero between render frames 80 and 106. Kind 37 adds a reflection record. Kinds 26 and 34
 * place and draw their bound billboard in world-coordinate mode, and kind 36 draws the scrolling
 * quad pair in the slot colour.
 * @param slot Writable animation slot; kind 28 rewrites its up vector.
 * @ghidraAddress USA: 0x800fa634
 */
void RenderSceneAnimationResourceModel(SceneAnimationSlot *slot);

#endif
