#ifndef XG1_N64_RACERSHADOW_H
#define XG1_N64_RACERSHADOW_H

/**
 * @file
 * Projected racer shadow object, its constants, and its construction, tracking, and rendering
 * routines.
 */

#include "n64/graphics/matrix.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponupdate.h"

/** Racer shadow dimensions and initial rendering state. */
enum {
    RACER_SHADOW_SCENE_ENABLED = 1,          /*!< Scene flag bit enabled for a new shadow. */
    RACER_SHADOW_STABLE_CONTACT_FRAMES = 10, /*!< Contact frames before stable projection. */
    RACER_SHADOW_CONTACT_OPACITY = 128,      /*!< Opacity while grounded. */
    RACER_SHADOW_INITIAL_OPACITY = 160,      /*!< Constructor alpha byte. */
    RACER_SHADOW_TRANSPARENCY_MAXIMUM = 255, /*!< Maximum racer transparency byte. */
    RACER_SHADOW_CULL_MARGIN = 500,          /*!< Extra world units beyond the view range. */
    RACER_SHADOW_TEXTURE_WIDTH = 16,         /*!< Texture width in texels. */
    RACER_SHADOW_TEXTURE_HEIGHT = 64,        /*!< Texture height in texels. */
    RACER_SHADOW_TEXTURE_MASK_S = 4,         /*!< Horizontal texture mask bits. */
    RACER_SHADOW_TEXTURE_MASK_T = 6,         /*!< Vertical texture mask bits. */
    RACER_SHADOW_SETUP_COMMANDS = 18,        /*!< Commands in the setup display list. */
    RACER_SHADOW_TEXTURES = 18,              /*!< Pointers in the vehicle texture table. */
    RACER_SHADOW_TRACKING_PLAYER_LIMIT =
        3 /*!< Shadow tracking is enabled only below three local players. */
};

/** Three raw words copied as a vector by the constructor and renderer. */
typedef struct {
    f32 values[3]; /*!< X, Y, and Z components. */
} RacerShadowVector;

/** Projected shadow object; inherited scene-state ranges remain unfinished. */
typedef struct {
    SceneObject scene;           /*!< Inherited update/render callbacks and list link. */
    RacerShadowVector position;  /*!< Projected world position. */
    Gfx *displayListStart;       /*!< First display-list command for the current render. */
    u32 flags;                   /*!< Scene flags, including the enabled bit. */
    u8 unrecoveredSceneState[4]; /*!< Inherited word at offset 0x24, meaning unfinished. */
    RacerShadowVector normal;    /*!< Track surface normal. */
    u8 unrecoveredStateBeforeTransform[0x14]; /*!< Unclassified bytes before the matrix. */
    f32 orientation[4][4];                    /*!< Shadow transform orientation matrix. */
    RacerPhysicsStateCandidate *racer;        /*!< Racer that the shadow follows. */
    RacerShadowVector forwardDirection;       /*!< Direction projected onto the surface. */
    s32 enabled;                              /*!< Nonzero permits rendering the shadow. */
    s32 remainingDelayTicks;                  /*!< Ticks before stable projection. */
    u8 color[4];                              /*!< Primitive red, green, blue, and alpha bytes. */
    u8 *texture;                              /*!< Vehicle-specific intensity texture. */
    u32 cachedRenderFrame;                    /*!< Last frame in which projection was refreshed. */
} RacerProjectedShadow;

/**
 * Length, in world units, of the gravity-direction probe from an airborne racer to the track.
 * @ghidraAddress USA: 0x8009dd18
 */
#define RACER_SHADOW_PROBE_DISTANCE 768.0f
/**
 * Opacity lost per world unit between an airborne racer and the probed track point.
 * @ghidraAddress USA: 0x8009dd20
 */
#define RACER_SHADOW_DISTANCE_FADE 0.25
/**
 * Opacity of an airborne shadow at zero height and the upper bound of the height fade.
 * @ghidraAddress USA: 0x8009dd28
 */
#define RACER_SHADOW_MAXIMUM_OPACITY 128.0f
/**
 * Scale applied to the sum of the model probe radius and rear render height while grounded.
 * @ghidraAddress USA: 0x8009dd30
 */
#define RACER_SHADOW_CONTACT_HEIGHT_SCALE 0.5
/**
 * World units subtracted from the scaled grounded height to place the shadow above the track.
 * @ghidraAddress USA: 0x8009dd38
 */
#define RACER_SHADOW_SURFACE_OFFSET 5.0
/**
 * Cosine substituted when the forward direction has zero length.
 * @ghidraAddress USA: 0x8009dd40
 */
#define RACER_SHADOW_ZERO_DIRECTION_COSINE 1.0f
/**
 * Cosine of a forward direction parallel to the normal; the shadow is not drawn.
 * @ghidraAddress USA: 0x8009dd44
 */
#define RACER_SHADOW_PARALLEL_COSINE 1.0f
/**
 * Cosine of a forward direction opposite to the normal; the shadow is not drawn.
 * @ghidraAddress USA: 0x8009dd48
 */
#define RACER_SHADOW_ANTIPARALLEL_COSINE -1.0f

/** Shadow display-list setup commands. @ghidraAddress USA: 0x8010acc8 */
extern Gfx g_adRacerShadowSetup[RACER_SHADOW_SETUP_COMMANDS];

/** Shadow texture pointers indexed by vehicle parameters' vehicle index.
 * @ghidraAddress USA: 0x8010ad58
 */
extern u8 *g_apRacerShadowTextures[RACER_SHADOW_TEXTURES];

/** Allocate and initialise a racer's projected shadow scene object.
 * On allocation failure, return -1 without changing the racer. On success,
 * install the update and render callbacks, copy position and aim direction,
 * set the initial colour and selected texture, and return zero.
 * @param racer Racer providing rear chassis position, aim direction, and vehicle index.
 * @return Zero on success or -1 if scene allocation fails.
 * @pre The racer and vehicle parameters remain valid while the shadow exists;
 * the vehicle index selects a valid texture table entry.
 * @ghidraAddress USA: 0x800d3ff0
 */
s32 CreateRacerProjectedShadow(RacerPhysicsStateCandidate *racer);
/** Copy the racer's second chassis endpoint and advance shadow activation.
 * Before activation, the delay ticks decrease only when fewer than three local players are
 * active. The shadow becomes enabled when the decremented delay falls to zero.
 * @param object Shadow object to update.
 * @param previous Unused previous scene object in the update chain.
 * @ghidraAddress USA: 0x800d40f8
 */
void UpdateRacerShadowTracking(SceneObject *object, SceneObject *previous);

/**
 * Draw the projected shadow once per viewport, updating its geometry once per frame.
 * @param camera Active viewport camera.
 * @param sceneObject Shadow object to draw.
 * @param bufferIndex Matrix buffer slot for this viewport.
 * @ghidraAddress USA: 0x800d4174
 */
void RenderRacerProjectedShadow(RaceViewportCameraCandidate *camera,
                                SceneObject *sceneObject,
                                s32 bufferIndex);

#endif
