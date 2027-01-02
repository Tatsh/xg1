#ifndef XG1_POOLEDSHOTS_H
#define XG1_POOLEDSHOTS_H

/**
 * @file
 * Shared pools of racer shots, impacts, and beams, their tuning constants and display lists, and
 * the routines that reset, draw, and fill the pools.
 */

#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender_types.h"

/** Pool capacities, shot states, mesh kinds, drawing parameters, and dispatch operations. */
enum {
    RACER_SHOT_CAPACITY = 50,           /*!< Slots in the shot pool. */
    RACER_BEAM_CAPACITY = 8,            /*!< Slots in the beam pool. */
    RACER_SHOT_IMPACT_STAGES = 18,      /*!< Impact stages, indexed by remaining impact ticks. */
    RACER_SHOT_IMPACT_TEXTURES = 6,     /*!< Impact texture groups. */
    RACER_SHOT_FLYING = 1,              /*!< Shot state of a shot in flight. */
    RACER_SHOT_IMPACT = 2,              /*!< Shot state of an impact animation. */
    RACER_SHOT_LARGE_QUAD = 1,          /*!< Mesh kind drawn with g_adRacerShotLargeMesh. */
    RACER_SHOT_SMALL_QUAD = 2,          /*!< Mesh kind drawn with g_adRacerShotSmallMesh. */
    RACER_SHOT_CULL_MARGIN = 500,       /*!< Distance added to the far clip distance for culling. */
    RACER_SHOT_FULL_TURN_DEGREES = 360, /*!< Range of the random roll of each impact stage. */
    RACER_SHOT_TEXTURE_SCALE = 0x4000,  /*!< Texture scale of the impact quads, one half. */
    RACER_BEAM_ALPHA = 128,             /*!< Primitive alpha of the red beams. */
    RACER_BEAM_ACTIVE = 1,              /*!< Beam state of an active beam. */
    RACER_BEAM_REFRESH_REQUESTED = 1,   /*!< Refresh request set by each beam fire request. */
    RACER_BEAM_TARGET_TRANSPARENCY_LIMIT = 128, /*!< Transparency above which racers are skipped. */
    RACER_SHOT_INPUT_EFFECT_FRAMES = 10, /*!< Input effect frames given to a racer that is hit. */
    RACER_SHOT_OPERATION_FIXED_IMPACT_FIRST =
        -3, /*!< Exact-position impact without a known caller. */
    RACER_SHOT_OPERATION_FIXED_IMPACT_LAST =
        -2,                           /*!< Exact-position impact without a known caller. */
    RACER_SHOT_OPERATION_IMPACT = -1, /*!< Impact at a randomly displaced position. */
    RACER_SHOT_OPERATION_BEAM = 0,    /*!< Extend or start the beam of a racer. */
    RACER_SHOT_OPERATION_LARGE = 1,   /*!< Fire a large shot from the racer. */
    RACER_SHOT_OPERATION_SMALL = 2    /*!< Fire a small shot from alternating barrels. */
};

/** World distance of one unit of beam length. */
#define RACER_BEAM_WORLD_LENGTH_SCALE 40.0
/** Distance from the beam line within which a racer is hit. */
#define RACER_BEAM_HIT_RADIUS 50.0
/** Smallest cosine between the aim direction and a racer for the racer to be targeted. */
#define RACER_BEAM_TARGET_ALIGNMENT 0.996f
/** Beam length of one world unit of distance. */
#define RACER_BEAM_LENGTH_FROM_DISTANCE 0.025
/** Factor applied to the velocities of a racer hit by a beam. */
#define RACER_BEAM_HIT_SPEED_SCALE 0.98f
/** Beam length set when a hit would shorten the beam to zero or less. */
#define RACER_BEAM_MINIMUM_LENGTH 0.1f
/** Damage of a beam hit on each update. */
#define RACER_BEAM_DAMAGE (1.0f / 12.0f)
/** Length of the impulse direction given to a racer hit by a shot. */
#define RACER_SHOT_IMPACT_IMPULSE 10.0f
/** Distance from a shot within which a racer is hit. */
#define RACER_SHOT_HIT_RADIUS 70.0
/** Factor applied to the velocities of a racer hit by a shot. */
#define RACER_SHOT_HIT_SPEED_SCALE 0.95f

/** Recovered view of the shot pool; the boundaries of the enclosing allocation are unverified. */
typedef struct {
    f32 upVectors[RACER_SHOT_CAPACITY][3];      /*!< Unit up vectors against gravity at launch. */
    f32 lateralVectors[RACER_SHOT_CAPACITY][3]; /*!< Velocity crossed with the up vector. */
    f32 positions[RACER_SHOT_CAPACITY][3];      /*!< World positions of shots and impacts. */
    f32 velocities[RACER_SHOT_CAPACITY][3];     /*!< World velocities of flying shots. */
    f32 damage[RACER_SHOT_CAPACITY];            /*!< Damage dealt by each shot on a hit. */
    s16 remainingTicks[RACER_SHOT_CAPACITY];    /*!< Updates until the slot is freed. */
    s16 states[RACER_SHOT_CAPACITY];            /*!< Zero when free, or a shot state. */
    s16 meshKinds[RACER_SHOT_CAPACITY];         /*!< Dispatch operation that filled the slot. */
    s16 impactTicks[RACER_SHOT_CAPACITY]; /*!< Impact counter, advanced on odd remaining ticks. */
    s16 activeCount;                      /*!< Number of slots with a non-zero state. */
} RacerShotPoolCandidate;

/** Incomplete prefix of the beam pool; do not allocate or stride pool objects with it. */
typedef struct {
    f32 directions[RACER_BEAM_CAPACITY][3]; /*!< Unit aim directions of the beams. */
    RacerPhysicsStateCandidate *owners[RACER_BEAM_CAPACITY]; /*!< Firing racers, or null. */
    f32 lengths[RACER_BEAM_CAPACITY];               /*!< Beam lengths in units of 40 world units. */
    s16 states[RACER_BEAM_CAPACITY];                /*!< Zero when free, or RACER_BEAM_ACTIVE. */
    s16 unrecoveredResetState[RACER_BEAM_CAPACITY]; /*!< Unrecovered halfwords, only cleared. */
    s16 refreshRequests[RACER_BEAM_CAPACITY]; /*!< Set by a fire request, cleared by the update. */
} RacerBeamPoolPrefixCandidate;

/**
 * Pool of shots and impacts.
 *
 * @ghidraAddress USA: 0x801827d8
 */
extern RacerShotPoolCandidate g_sRacerShotPool;
/**
 * Pool of beams.
 *
 * @ghidraAddress USA: 0x801806f8
 */
extern RacerBeamPoolPrefixCandidate g_sRacerBeamPool;
/** Beam-pool tail halfword cleared after slot reset; no reader identified.
 * @ghidraAddress USA: 0x801807c8
 */
extern s16 g_nRacerBeamPoolResetWord;
/** Initial beam reach loaded when all beam slots reset, 5.0f.
 * @ghidraAddress USA: 0x8009cc08
 */
extern const f32 g_flRacerBeamInitialLength;

/** Reset all shot states and all beam slots before scene loading.
 * @pre Shared shot and beam pools are writable.
 * @ghidraAddress USA: 0x800c2588
 */
void ResetPooledRacerShots(void);
/**
 * Render state set before the flying shots.
 *
 * @ghidraAddress USA: 0x80109678
 */
extern Gfx g_adRacerShotBaseSetup[];
/**
 * Render state set before the large shots.
 *
 * @ghidraAddress USA: 0x801097b8
 */
extern Gfx g_adRacerShotLargeMeshSetup[];
/**
 * Render state set before the small shots.
 *
 * @ghidraAddress USA: 0x80109840
 */
extern Gfx g_adRacerShotSmallMeshSetup[];
/**
 * Render state set before the beams.
 *
 * @ghidraAddress USA: 0x801096e8
 */
extern Gfx g_adRacerBeamSetup[];
/**
 * Render state set before the impacts.
 *
 * @ghidraAddress USA: 0x80109750
 */
extern Gfx g_adRacerShotImpactSetup[];
/**
 * Camera-facing mesh of a large shot.
 *
 * @ghidraAddress USA: 0x8010b220
 */
extern Gfx g_adRacerShotLargeMesh[];
/**
 * Camera-facing mesh of a small shot.
 *
 * @ghidraAddress USA: 0x8010b1c0
 */
extern Gfx g_adRacerShotSmallMesh[];
/**
 * Beam mesh, scaled along its Z axis by the beam length.
 *
 * @ghidraAddress USA: 0x80139728
 */
extern Gfx g_adRacerBeamMesh[];
/**
 * Texture loads of the impact texture groups, each drawn once before the first stage of its group.
 *
 * @ghidraAddress USA: 0x80109b68
 */
extern Gfx *g_apRacerShotImpactTextureSetup[RACER_SHOT_IMPACT_TEXTURES];
/**
 * Texture group of each impact stage.
 *
 * @ghidraAddress USA: 0x80109b80
 */
extern u8 g_abRacerShotImpactTextureGroups[RACER_SHOT_IMPACT_STAGES];
/**
 * Primitive alpha of each impact stage.
 *
 * @ghidraAddress USA: 0x80109b94
 */
extern u8 g_abRacerShotImpactAlpha[RACER_SHOT_IMPACT_STAGES];
/**
 * Mesh of each impact stage.
 *
 * @ghidraAddress USA: 0x80109ba8
 */
extern Gfx *g_apRacerShotImpactMeshes[RACER_SHOT_IMPACT_STAGES];
/**
 * Draw the flying shots, active beams, and impacts of the shared pools for one camera.
 *
 * Shots and impacts outside the far clip distance plus RACER_SHOT_CULL_MARGIN on any axis, or
 * behind the camera, are skipped. Impacts are drawn from the last stage to the first with a random
 * roll for each stage.
 *
 * @param camera The camera of the view being drawn.
 * @param bufferIndex The index of the matrix buffer of the current frame.
 * @ghidraAddress USA: 0x800c2fe0
 */
void RenderPooledRacerShots(WeaponRenderCameraCandidate *camera, s32 bufferIndex);
/**
 * Fill a shot, impact, or beam slot.
 *
 * An impact operation fills a free shot slot at a position. The beam operation extends the beam of
 * the racer, or starts one in a free slot, and requests its refresh. A large or small shot
 * operation aims with a lead at the best aligned racer of transparency 128 or less, or along the
 * aim direction, and fills a free shot slot.
 *
 * @param racer The firing racer, or null for an impact.
 * @param position The impact position, or null for a shot or beam.
 * @param operation The dispatch operation.
 * @return One after a beam request or a shot request with room in the pool, otherwise zero.
 * @ghidraAddress USA: 0x800c3d08
 */
s32 DispatchRacerShotOperation(RacerPhysicsStateCandidate *racer, f32 position[3], s32 operation);

#endif
