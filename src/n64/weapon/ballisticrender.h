#ifndef XG1_N64_BALLISTICRENDER_H
#define XG1_N64_BALLISTICRENDER_H

/**
 * @file
 * Ballistic projectile layout, display lists, and the renderer of its model and trail.
 */

#include "n64/weapon/projectilerender.h"
#include "n64/weapon/weaponrender.h"

/** Ballistic projectile lifecycle values observed by rendering. */
enum {
    BALLISTIC_PROJECTILE_TERMINAL = 1 /*!< Emit an empty alternate display list. */
};

/** Uniform projectile model scale before orientation and translation. */
#define BALLISTIC_MODEL_SCALE 2.0f
/** Model correction about the X axis, in degrees. */
#define BALLISTIC_MODEL_X_ROTATION -90.0f

/**
 * Incomplete ballistic effect prefix through offset 0x267 of a 0x270-byte pool slot.
 * Trail positions are relative to the projectile position. Do not allocate or stride slots
 * with this prefix. Bytes 0x21c..0x21d, 0x22c..0x247, and the remaining suffix are unfinished.
 */
typedef struct BallisticProjectilePrefix BallisticProjectilePrefix;

/** Ballistic trail storage and the verified common combat-effect callbacks. */
struct BallisticProjectilePrefix {
    ProjectileVector3 velocity; /*!< World displacement per update. */
    ProjectileVector3 trailUp;  /*!< Up direction for model orientation and trail normals. */
    Vtx *cachedTrailVertices;   /*!< Last generated 64-vertex trail allocation. */
    ProjectileVector3
        trailPositions[PROJECTILE_TRAIL_POINT_CAPACITY]; /*!< Relative trail history. */
    s16 trailNormals[PROJECTILE_TRAIL_SIDES][PROJECTILE_TRAIL_POINT_CAPACITY]
                    [3];        /*!< Normals scaled by 4096. */
    s32 activePathSample;       /*!< Active branch sample copied into the track probe. */
    s32 pathNodes[2];           /*!< Track node pair copied into the track probe. */
    f32 inheritedSpeed;         /*!< Racer speed magnitude, capped during construction. */
    f32 trailMaximumRadius;     /*!< Radius threshold for switching to the restart increment. */
    f32 trailRadiusStep;        /*!< Initial radius increment per history point. */
    f32 trailRadiusRestart;     /*!< Radius increment after the threshold. */
    s16 trailAngle;             /*!< Normal-ring angle in binary turns. */
    s16 trailAngleStep;         /*!< Signed ring-angle increment per update. */
    u16 unrecovered21c;         /*!< Constructor clears this halfword. */
    s16 trailPointCount;        /*!< Active history length, normally 16 and at most 16. */
    s16 trailWriteIndex;        /*!< Most recently updated history point. */
    s16 collisionDelay;         /*!< Updates before movement probes begin. */
    s16 lifetime;               /*!< Remaining active updates before the terminal transition. */
    s16 phase;                  /*!< Lifecycle phase; phase one renders an empty list. */
    s16 cachedTrailBufferIndex; /*!< Buffer index for the cached trail vertices, initially -1. */
    s16 lensFlareIndex;         /*!< Reusable lens-flare index acquired by the constructor. */
    u8 unrecovered22c[28];      /*!< Unrecovered bytes at 0x22c..0x247, not proven padding. */
    ProjectileVector3 position; /*!< World position used by the common effect prefix. */
    Gfx *displayList;           /*!< Alternate display list generated for the current view. */
    u16 flags;                  /*!< Scene visibility and deferred rendering flags. */
    s16 poolKind;               /*!< Combat-effect subtype supplied to the allocator. */
    void *next;                 /*!< Following slot in the active or free combat-effect list. */
    void (*update)(BallisticProjectilePrefix *, void *); /*!< Per-update lifecycle callback. */
    void (*render)(RacerCameraState *,
                   BallisticProjectilePrefix *,
                   s32); /*!< Per-view display-list callback. */
};

/**
 * Opaque-model render setup, including depth buffering and geometry modes.
 * @ghidraAddress USA: 0x8010aa40
 */
extern Gfx g_adBallisticProjectileModelSetup[11];
/**
 * Translucent trail render setup and white primitive colour with alpha 128.
 * @ghidraAddress USA: 0x8010aa98
 */
extern Gfx g_adBallisticProjectileTrailSetup[13];
/**
 * Two-texture trail tile setup, followed by texture enable and list termination.
 * @ghidraAddress USA: 0x8010ab00
 */
extern Gfx g_adBallisticProjectileTrailTextures[16];

/**
 * Render a ballistic projectile model and its three-sided trail for one view.
 * Reuse trail vertices when the buffer index equals the cached index. Terminal phase one
 * emits only an empty alternate list and does not reserve a matrix or write main commands.
 * @param camera Initialised camera providing world-space eye coordinates.
 * @param projectile Writable ballistic effect prefix with valid direction and trail history.
 * @param bufferIndex Matrix bank, zero or one; also identifies the cached trail allocation.
 * @pre Active point count is at most 16. A positive count requires an in-range write index.
 * Alternate storage has room for 64 vertices and ten commands when rebuilding the trail.
 * Main storage has room for three commands, and the scene matrix pool has two free entries.
 * A reused trail requires a valid cached 64-vertex allocation.
 * @ghidraAddress USA: 0x800d25ec
 */
void RenderBallisticRacerProjectile(RacerCameraState *camera,
                                    BallisticProjectilePrefix *projectile,
                                    s32 bufferIndex);

#endif
