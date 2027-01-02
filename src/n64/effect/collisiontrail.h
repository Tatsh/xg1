#ifndef XG1_COLLISIONTRAIL_H
#define XG1_COLLISIONTRAIL_H

/**
 * @file
 * Racer collision trail effect, its constants and display lists, and its construction, update,
 * and render routines.
 */

#include "n64/weapon/pooledshots.h"
#include "n64/weapon/projectilerender.h"

/** Minimum boost strength retained by an active trail. @ghidraAddress USA: 0x8009eaa8 */
#define COLLISION_TRAIL_MINIMUM_BOOST 0.1
/** Single-precision replacement boost strength. @ghidraAddress USA: 0x8009eab0 */
#define COLLISION_TRAIL_MINIMUM_BOOST_FLOAT 0.1f
/** Per-refresh displacement along weapon aim, in world units. @ghidraAddress USA: 0x8009eab8 */
#define COLLISION_TRAIL_MOTION_STEP 70.0
/** Convert SDK trigonometric samples to unit components. @ghidraAddress USA: 0x8009eac0 */
#define COLLISION_TRAIL_TRIG_SCALE (1.0 / 32768.0)
/** Fixed-point multiplier for stored unit normals. @ghidraAddress USA: 0x8009eac8 */
#define COLLISION_TRAIL_STORED_NORMAL_SCALE 4096.0f
/** Exclusive radial-search upper bound, in world units. @ghidraAddress USA: 0x8009eacc */
#define COLLISION_TRAIL_SEARCH_RADIUS 99999.0f
/** Exclusive collision distance from the selected trail point. @ghidraAddress USA: 0x8009ead0 */
#define COLLISION_TRAIL_COLLISION_RADIUS 50.0
/** Multiplier of post-impact health for both velocity vectors. @ghidraAddress USA: 0x8009ead8 */
#define COLLISION_TRAIL_HEALTH_SPEED_SCALE 0.0099
/** Damage argument supplied for a successful point collision. */
#define COLLISION_TRAIL_DAMAGE (1.0f / 6.0f)
/** Initial radius cap for a newly allocated trail. @ghidraAddress USA: 0x8009ea90 */
extern const f32 g_flCollisionTrailMaximumRadius;
/** Fraction of the radius cap retracted on each update. @ghidraAddress USA: 0x8009ea98 */
extern const f64 g_dCollisionTrailRadiusRetraction;
/** Initial radial growth per update. @ghidraAddress USA: 0x8009eaa0 */
extern const f32 g_flCollisionTrailRadiusGrowth;

/** Ring-buffer dimensions, angle steps, collision response, and rendering parameters. */
enum {
    COLLISION_TRAIL_POINT_CAPACITY = 16, /*!< Number of relative trail positions. */
    COLLISION_TRAIL_POOL_FLAGS = 3,      /*!< Render and update bits enabled after allocation. */
    COLLISION_TRAIL_INITIAL_ANGLE_BOUND = -32768, /*!< Signed SDK random bound for a half turn. */
    COLLISION_TRAIL_INITIAL_ANGLE_STEP = 4096,    /*!< Angular step in SDK turn units. */
    COLLISION_TRAIL_INITIAL_LIFETIME = 600,       /*!< Initial update countdown. */
    COLLISION_TRAIL_UNCACHED_BUFFER = -1,         /*!< No graphics bank has cached the trail yet. */
    COLLISION_TRAIL_SIDE_ANGLE = 0x5555,   /*!< Unsigned angle step between three radial normals. */
    COLLISION_TRAIL_ANGLE_MASK = 0xffff,   /*!< One-turn wrap mask for SDK angle units. */
    COLLISION_TRAIL_RANDOM_TURN_BOUND = 2, /*!< Random bound for reversing the angle step. */
    COLLISION_TRAIL_NO_POINT = -1,      /*!< No eligible sample in the radial collision search. */
    COLLISION_TRAIL_IMPACT_FRAMES = 10, /*!< Input-effect duration after a collision. */
    COLLISION_TRAIL_SIDES = 3,          /*!< Radial normal vectors per trail point. */
    COLLISION_TRAIL_VERTICES_PER_POINT = COLLISION_TRAIL_SIDES + 1, /*!< Centre and three edges. */
    COLLISION_TRAIL_VERTEX_COUNT = COLLISION_TRAIL_POINT_CAPACITY *
        COLLISION_TRAIL_VERTICES_PER_POINT,   /*!< Total vertices in a cached trail mesh. */
    COLLISION_TRAIL_FIRST_S = 0x1f80,         /*!< First longitudinal texture coordinate. */
    COLLISION_TRAIL_LAST_S = 0x80,            /*!< Final longitudinal texture coordinate. */
    COLLISION_TRAIL_S_STEP = 0x200,           /*!< Longitudinal texture step per point. */
    COLLISION_TRAIL_CENTER_T = 1792,          /*!< Centre-vertex transverse texture coordinate. */
    COLLISION_TRAIL_EDGE_T = 256,             /*!< Edge-vertex transverse texture coordinate. */
    COLLISION_TRAIL_HALO_TILE_EXTENT = 16,    /*!< Halo tile extent in RDP quarter-texel units. */
    COLLISION_TRAIL_HALO_RANDOM_RANGE = 64,   /*!< Random range of halo colour components. */
    COLLISION_TRAIL_HALO_COLOR_MINIMUM = 192, /*!< Additive halo colour component minimum. */
    COLLISION_TRAIL_HALO_OPACITY = 255,       /*!< Full halo opacity. */
    COLLISION_TRAIL_SETUP_COMMANDS = 13,      /*!< Graphics commands in the shared setup list. */
    COLLISION_TRAIL_MATERIAL_COMMANDS = 16    /*!< Graphics commands in the trail material list. */
};

/** Incomplete pool-slot view; never allocate or stride slots through this prefix. */
typedef struct RacerCollisionTrailPrefixCandidate RacerCollisionTrailPrefixCandidate;

/**
 * Incomplete 0x268-byte view of a 0x270-byte pool slot.
 * Storage at 0x208 and 0x218 remains unrecovered after constructor, updater, and renderer review.
 * Unaccessed storage is not established padding, and the final eight slot bytes are unmodelled.
 */
struct RacerCollisionTrailPrefixCandidate {
    RacerPhysicsStateCandidate *owner; /*!< Racer providing the weapon attachment and axes. */
    Vtx *cachedTrailVertices;          /*!< Vertex cache in the alternate graphics arena. */
    f32 trailPositions[COLLISION_TRAIL_POINT_CAPACITY][3]; /*!< Offsets from the current origin. */
    s16 trailNormals[COLLISION_TRAIL_SIDES][COLLISION_TRAIL_POINT_CAPACITY]
                    [3]; /*!< Fixed normals. */
    s32 trailAngle;      /*!< Current SDK angle; the updater narrows to 16 bits after stepping. */
    s32 trailAngleStep;  /*!< Signed increment, randomly reversed after a refresh. */
    s32 updateTrail;     /*!< XOR-toggle; a nonzero result refreshes the ring buffer. */
    f32 trailMaximumRadius;          /*!< Radius limit used while building the visible mesh. */
    f32 trailRadiusStep;             /*!< Radius increment before the maximum. */
    f32 trailRadiusAfterMaximumStep; /*!< Radius increment after the maximum. */
    s32 trailPointCount; /*!< Ring length, initialised to 16; valid range is one through 16. */
    s32 trailWriteIndex; /*!< Most recently reset ring entry, within the ring length. */
    u8 unrecoveredTrailState[4]; /*!< Unresolved storage at 0x208. */
    s32 weaponType;              /*!< Weapon code copied from the owner at construction. */
    s32 remainingTicks; /*!< Nonzero values decrement; an initial zero requests pool removal. */
    s32 cachedTrailBufferIndex;      /*!< Graphics bank of the cached mesh, initially -1. */
    u8 unrecoveredRenderState[0x30]; /*!< Unresolved storage at 0x218 through 0x247. */
    f32 position[3];                 /*!< Current world origin from the weapon attachment. */
    Gfx *displayListStart;           /*!< First command of the most recent generated list. */
    u16 flags;    /*!< Combat-pool rendering flags; construction sets the low two bits. */
    s16 poolKind; /*!< Combat-effect pool discriminator. */
    void *next;   /*!< Next combat-pool object. */
    void (*update)(RacerCollisionTrailPrefixCandidate *object,
                   void *previous); /*!< Update callback. */
    void (*render)(RacerCameraState *camera,
                   RacerCollisionTrailPrefixCandidate *object,
                   s32 bufferIndex); /*!< Render callback. */
};

/** Halo angle change in degrees per lateral displacement unit. @ghidraAddress USA: 0x8009eae8 */
#define COLLISION_TRAIL_HALO_ROTATION_SCALE 0.1
/** Halo translation along the facing axis, in world units. @ghidraAddress USA: 0x8009eaf0 */
#define COLLISION_TRAIL_HALO_DEPTH_OFFSET -10.0f
/** Radius of the first rendered trail cross-section. @ghidraAddress USA: 0x8009eaf4 */
#define COLLISION_TRAIL_INITIAL_RADIUS 5.0f
/** Convert stored fixed-point normals to floating point. @ghidraAddress USA: 0x8009eaf8 */
#define COLLISION_TRAIL_NORMAL_SCALE (1.0f / 4096.0f)

/** Halo colour uses primitive RGB and texture-modulated primitive alpha. */
#define COLLISION_TRAIL_CC_HALO 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0
/** Pass the preceding combiner colour and alpha to the next cycle. */
#define COLLISION_TRAIL_CC_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED

/**
 * Shared rendering setup, including its end command.
 * @ghidraAddress USA: 0x8010d998
 */
extern Gfx g_adCollisionTrailSetup[COLLISION_TRAIL_SETUP_COMMANDS];
/**
 * Trail texture and material setup, including its end command.
 * @ghidraAddress USA: 0x8010da00
 */
extern Gfx g_adCollisionTrailMaterial[COLLISION_TRAIL_MATERIAL_COMMANDS];

/**
 * Allocate and initialise a collision trail; allocation failure returns without a new object.
 * @param racer Readable owner with a configured weapon code and chassis endpoints.
 * @ghidraAddress USA: 0x800f4f30
 */
void CreateRacerCollisionTrail(RacerPhysicsStateCandidate *racer);
/**
 * Update the attachment origin, alternating ring refresh, and racer collisions.
 * Nonzero remaining ticks decrement before the movement cutoff test. An initial zero requests
 * removal but still performs the update. All 16 radial distances participate in collision search.
 * For each other racer, select the smallest sample radius greater than its origin distance,
 * then test only that sample against the collision radius. Health after impact scales both
 * velocity vectors even when the impact helper suppresses damage.
 * @param object Writable trail prefix with a valid owner and complete weapon controller.
 * @param previous Retained callback argument; the original routine does not read it.
 * @pre Ring length is one through 16 and the write index is valid. Owner axes generate nonzero
 * radial vectors. Racer storage, impact dependencies, and random state are valid. Vector
 * arithmetic is finite, normal conversions fit signed 32 bits, and updateTrail is zero or one.
 * @ghidraAddress USA: 0x800f5090
 */
void UpdateRacerCollisionTrail(RacerCollisionTrailPrefixCandidate *object, void *previous);
/**
 * Build or reuse a trail mesh and draw the animated halo and trail material.
 * @param camera Readable eye, target, and up vectors.
 * @param object Writable trail prefix with valid ring and normal data.
 * @param bufferIndex Graphics bank, zero or one.
 * @pre Graphics, vertex, matrix, texture, and random storage are valid and have sufficient space.
 * @ghidraAddress USA: 0x800f568c
 */
void RenderRacerCollisionTrail(RacerCameraState *camera,
                               RacerCollisionTrailPrefixCandidate *object,
                               s32 bufferIndex);

#endif
