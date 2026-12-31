#ifndef XG1_POOLEDSHOTS_H
#define XG1_POOLEDSHOTS_H

#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender_types.h"

enum {
    RACER_SHOT_CAPACITY = 50,
    RACER_BEAM_CAPACITY = 8,
    RACER_SHOT_IMPACT_STAGES = 18,
    RACER_SHOT_IMPACT_TEXTURES = 6,
    RACER_SHOT_FLYING = 1,
    RACER_SHOT_IMPACT = 2,
    RACER_SHOT_LARGE_QUAD = 1,
    RACER_SHOT_SMALL_QUAD = 2,
    RACER_SHOT_CULL_MARGIN = 500,
    RACER_SHOT_FULL_TURN_DEGREES = 360,
    RACER_SHOT_TEXTURE_SCALE = 0x4000,
    RACER_BEAM_ALPHA = 128,
    RACER_BEAM_ACTIVE = 1,
    RACER_BEAM_REFRESH_REQUESTED = 1,
    RACER_BEAM_TARGET_TRANSPARENCY_LIMIT = 128,
    RACER_SHOT_INPUT_EFFECT_FRAMES = 10,
    RACER_SHOT_OPERATION_FIXED_IMPACT_FIRST = -3,
    RACER_SHOT_OPERATION_FIXED_IMPACT_LAST = -2,
    RACER_SHOT_OPERATION_IMPACT = -1,
    RACER_SHOT_OPERATION_BEAM = 0,
    RACER_SHOT_OPERATION_LARGE = 1,
    RACER_SHOT_OPERATION_SMALL = 2
};

#define RACER_BEAM_WORLD_LENGTH_SCALE 40.0
#define RACER_BEAM_HIT_RADIUS 50.0
#define RACER_BEAM_TARGET_ALIGNMENT 0.996f
#define RACER_BEAM_LENGTH_FROM_DISTANCE 0.025
#define RACER_BEAM_HIT_SPEED_SCALE 0.98f
#define RACER_BEAM_MINIMUM_LENGTH 0.1f
#define RACER_BEAM_DAMAGE (1.0f / 12.0f)
#define RACER_SHOT_IMPACT_IMPULSE 10.0f
#define RACER_SHOT_HIT_RADIUS 70.0
#define RACER_SHOT_HIT_SPEED_SCALE 0.95f

/* Recovered pool view; enclosing allocation boundaries remain unverified. */
typedef struct {
    f32 upVectors[RACER_SHOT_CAPACITY][3];
    f32 lateralVectors[RACER_SHOT_CAPACITY][3];
    f32 positions[RACER_SHOT_CAPACITY][3];
    f32 velocities[RACER_SHOT_CAPACITY][3];
    f32 damage[RACER_SHOT_CAPACITY];
    s16 remainingTicks[RACER_SHOT_CAPACITY];
    s16 states[RACER_SHOT_CAPACITY];
    s16 meshKinds[RACER_SHOT_CAPACITY];
    s16 impactTicks[RACER_SHOT_CAPACITY];
    s16 activeCount;
} RacerShotPoolCandidate;

/* Incomplete beam pool prefix; do not allocate or stride pool objects. */
typedef struct {
    f32 directions[RACER_BEAM_CAPACITY][3];
    RacerPhysicsStateCandidate *owners[RACER_BEAM_CAPACITY];
    f32 lengths[RACER_BEAM_CAPACITY];
    s16 states[RACER_BEAM_CAPACITY];
    s16 unrecoveredResetState[RACER_BEAM_CAPACITY];
    s16 refreshRequests[RACER_BEAM_CAPACITY];
} RacerBeamPoolPrefixCandidate;

/** @ghidraAddress USA: 0x801827d8 */
extern RacerShotPoolCandidate g_sRacerShotPool;
/** @ghidraAddress USA: 0x801806f8 */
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
/** @ghidraAddress USA: 0x80109678 */
extern Gfx g_adRacerShotBaseSetup[];
/** @ghidraAddress USA: 0x801097b8 */
extern Gfx g_adRacerShotLargeMeshSetup[];
/** @ghidraAddress USA: 0x80109840 */
extern Gfx g_adRacerShotSmallMeshSetup[];
/** @ghidraAddress USA: 0x801096e8 */
extern Gfx g_adRacerBeamSetup[];
/** @ghidraAddress USA: 0x80109750 */
extern Gfx g_adRacerShotImpactSetup[];
/** @ghidraAddress USA: 0x8010b220 */
extern Gfx g_adRacerShotLargeMesh[];
/** @ghidraAddress USA: 0x8010b1c0 */
extern Gfx g_adRacerShotSmallMesh[];
/** @ghidraAddress USA: 0x80139728 */
extern Gfx g_adRacerBeamMesh[];
/** @ghidraAddress USA: 0x80109b68 */
extern Gfx *g_apRacerShotImpactTextureSetup[RACER_SHOT_IMPACT_TEXTURES];
/** @ghidraAddress USA: 0x80109b80 */
extern u8 g_abRacerShotImpactTextureGroups[RACER_SHOT_IMPACT_STAGES];
/** @ghidraAddress USA: 0x80109b94 */
extern u8 g_abRacerShotImpactAlpha[RACER_SHOT_IMPACT_STAGES];
/** @ghidraAddress USA: 0x80109ba8 */
extern Gfx *g_apRacerShotImpactMeshes[RACER_SHOT_IMPACT_STAGES];
/** @ghidraAddress USA: 0x800c2fe0 */
void RenderPooledRacerShots(WeaponRenderCameraCandidate *camera, s32 bufferIndex);
/** @ghidraAddress USA: 0x800c3d08 */
s32 DispatchRacerShotOperation(RacerPhysicsStateCandidate *racer, f32 position[3], s32 operation);

#endif
