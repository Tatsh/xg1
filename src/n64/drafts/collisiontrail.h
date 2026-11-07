#ifndef XG1_COLLISIONTRAIL_DRAFT_H
#define XG1_COLLISIONTRAIL_DRAFT_H

#include "pooledshots.h"
#include "projectilerender.h"

enum {
    COLLISION_TRAIL_POINT_CAPACITY = 16,
    COLLISION_TRAIL_SIDES = 3,
    COLLISION_TRAIL_VERTICES_PER_POINT = COLLISION_TRAIL_SIDES + 1,
    COLLISION_TRAIL_VERTEX_COUNT = COLLISION_TRAIL_POINT_CAPACITY *
        COLLISION_TRAIL_VERTICES_PER_POINT,
    COLLISION_TRAIL_FIRST_S = 0x1f80,
    COLLISION_TRAIL_LAST_S = 0x80,
    COLLISION_TRAIL_S_STEP = 0x200,
    COLLISION_TRAIL_CENTER_T = 1792,
    COLLISION_TRAIL_EDGE_T = 256,
    COLLISION_TRAIL_HALO_TILE_EXTENT = 16,
    COLLISION_TRAIL_HALO_RANDOM_RANGE = 64,
    COLLISION_TRAIL_HALO_COLOR_MINIMUM = 192,
    COLLISION_TRAIL_HALO_OPACITY = 255,
    COLLISION_TRAIL_SETUP_COMMANDS = 13,
    COLLISION_TRAIL_MATERIAL_COMMANDS = 16
};

typedef struct RacerCollisionTrailPrefixCandidate RacerCollisionTrailPrefixCandidate;

/* Incomplete view of a 0x270-byte pool slot; two allocated ranges remain unfinished. */
struct RacerCollisionTrailPrefixCandidate {
    RacerPhysicsStateCandidate *owner;
    Vtx *cachedTrailVertices;
    f32 trailPositions[COLLISION_TRAIL_POINT_CAPACITY][3];
    s16 trailNormals[COLLISION_TRAIL_SIDES][COLLISION_TRAIL_POINT_CAPACITY][3];
    s32 trailAngle;
    s32 trailAngleStep;
    s32 updateTrail;
    f32 trailMaximumRadius;
    f32 trailRadiusStep;
    f32 trailRadiusAfterMaximumStep;
    s32 trailPointCount;
    s32 trailWriteIndex;
    u8 unrecoveredTrailState[4]; /* +0x208 */
    s32 weaponType;
    s32 remainingTicks;
    s32 cachedTrailBufferIndex;
    u8 unrecoveredRenderState[0x30]; /* +0x218 */
    f32 position[3];
    Gfx *displayListStart;
    u16 flags;
    s16 poolKind;
    void *next;
    void (*update)(RacerCollisionTrailPrefixCandidate *object, void *previous);
    void (*render)(RacerCameraState *camera,
                   RacerCollisionTrailPrefixCandidate *object,
                   s32 bufferIndex);
};

/** @ghidraAddress USA: 0x8009eae8 */
#define COLLISION_TRAIL_HALO_ROTATION_SCALE 0.1
/** @ghidraAddress USA: 0x8009eaf0 */
#define COLLISION_TRAIL_HALO_DEPTH_OFFSET -10.0f
/** @ghidraAddress USA: 0x8009eaf4 */
#define COLLISION_TRAIL_INITIAL_RADIUS 5.0f
/** @ghidraAddress USA: 0x8009eaf8 */
#define COLLISION_TRAIL_NORMAL_SCALE (1.0f / 4096.0f)

#define COLLISION_TRAIL_CC_HALO 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0
#define COLLISION_TRAIL_CC_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED

/** @ghidraAddress USA: 0x8010d998 */
extern Gfx g_adCollisionTrailSetup[COLLISION_TRAIL_SETUP_COMMANDS];
/** @ghidraAddress USA: 0x8010da00 */
extern Gfx g_adCollisionTrailMaterial[COLLISION_TRAIL_MATERIAL_COMMANDS];

/** @ghidraAddress USA: 0x800f4f30 */
void CreateRacerCollisionTrail(RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x800f5090 */
void UpdateRacerCollisionTrail(RacerCollisionTrailPrefixCandidate *object, void *previous);
/**
 * @stub
 * Exact instructions and remaining pool storage are unfinished.
 * @ghidraAddress USA: 0x800f568c
 */
void RenderRacerCollisionTrail(RacerCameraState *camera,
                               RacerCollisionTrailPrefixCandidate *object,
                               s32 bufferIndex);

#endif
