#ifndef XG1_WEAPONPROJECTILE_DRAFT_H
#define XG1_WEAPONPROJECTILE_DRAFT_H
#include "combateffect.h"
#include "gu.h"
#include "lensflare.h"
#include "math.h"
#include "racerphysics.h"
#include "random.h"
#include "sound.h"

enum {
    PROJECTILE_TRAIL_POINT_CAPACITY = 16,
    PROJECTILE_TRAIL_SIDES = 3,
    PROJECTILE_FORMATION_COUNT = 5
};
typedef struct {
    f32 values[3];
} ProjectileVector3;
typedef struct RacerWeaponProjectileCandidate RacerWeaponProjectileCandidate;
/* Incomplete formation prefix; do not allocate or stride formation objects. */
typedef struct {
    TrackPathProbeCandidate path;
    f32 velocity[3];
    RacerWeaponProjectileCandidate *projectiles[PROJECTILE_FORMATION_COUNT];
} ProjectileFormationPrefixCandidate;
/* Incomplete 0x26c-byte prefix of a 0x270-byte pool slot; do not stride pool objects. */
struct RacerWeaponProjectileCandidate {
    ProjectileVector3 velocity;
    ProjectileVector3 trailUp;
    Gfx *model;
    RacerPhysicsStateCandidate *owner;
    Vtx *cachedTrailVertices;
    ProjectileVector3 trailPositions[PROJECTILE_TRAIL_POINT_CAPACITY];
    s16 trailNormals[PROJECTILE_TRAIL_SIDES][PROJECTILE_TRAIL_POINT_CAPACITY][3];
    Gfx *trailMaterial;
    s32 activePathSample;
    s32 pathNodes[2];
    RacerPhysicsStateCandidate *target;
    ProjectileFormationPrefixCandidate *formation;
    f32 trailMaximumRadius;
    f32 trailRadiusStep;
    f32 trailRadiusRestart;
    s16 trailAngle;
    s16 trailAngleStep;
    s16 updateTrail;
    s16 trailPointCount;
    s16 trailWriteIndex;
    u8 unrecovered232[2]; /* No reader or writer established; not proven padding. */
    s16 kind;
    s16 lifetime;
    s16 excludedRacerMask;
    s16 targetSearchTicks;
    s16 impactDelay;
    s16 formationIndex;
    s16 trackingSoundTicks;
    s16 cachedTrailBufferIndex;
    s16 lensFlareIndex;
    ProjectileVector3 position;
    Gfx *displayList;
    u16 flags;
    s16 poolKind;
    void *next;
    void (*update)(RacerWeaponProjectileCandidate *, void *);
    void (*render)(RacerCameraState *, RacerWeaponProjectileCandidate *, s32, const u8 *);
    s32 soundHandle;
};
enum {
    PROJECTILE_EXPIRED = 999,
    PROJECTILE_TRAIL_DISABLED = 99,
    PROJECTILE_STRAIGHT_FIRST = 5,
    PROJECTILE_STRAIGHT_LAST = 6,
    PROJECTILE_HOMING_FIRST = 7,
    PROJECTILE_HOMING_LAST = 11,
    PROJECTILE_TRACK_IMPACT_FIRST = 12,
    PROJECTILE_TRACK_IMPACT_LAST = 16,
    PROJECTILE_FORMATION_FIRST = 17,
    PROJECTILE_FORMATION_LAST = 21,
    PROJECTILE_PROBE_RADIUS = 50,
    PROJECTILE_TARGET_SEARCH_TICKS = 120,
    PROJECTILE_TRACKING_SOUND_INTERVAL = 10,
    PROJECTILE_TRACKING_SAMPLE = 27,
    PROJECTILE_SOUND_VOLUME = 0x8000,
    PROJECTILE_NO_LISTENER = -1,
    PROJECTILE_SOUND_NONE = -1,
    PROJECTILE_SOUND_PENDING = -2,
    PROJECTILE_INVISIBLE = 255,
    PROJECTILE_ANGLE_THIRD_TURN = 0x5555,
    PROJECTILE_RANDOM_DIRECTIONS = 16,
    PROJECTILE_RANDOM_ANGLE_SHIFT = 12,
    PROJECTILE_RANDOM_ANGLE_MASK = 0xf000
};
#define PROJECTILE_SPEED 150.0
#define PROJECTILE_LOCK_MIN_DOT 0.707
#define PROJECTILE_STEERING_LIMIT 0.05
#define PROJECTILE_SEARCH_DISTANCE 9999.0f
#define PROJECTILE_SEARCH_FORWARD_LIMIT 4096.0
#define PROJECTILE_SEARCH_MIN_DOT 0.866
#define PROJECTILE_HIT_RADIUS 80.0f
#define PROJECTILE_ALT_HIT_RADIUS 160.0f
#define PROJECTILE_TRIG_SCALE (1.0 / 32768.0)
#define PROJECTILE_NORMAL_SCALE 4096.0f
#define PROJECTILE_TRAIL_JITTER (10.0 / 32768.0)
#define PROJECTILE_COPY(destination, source) ((destination) = (source))
#define PROJECTILE_NORMALIZE(vector)                                                               \
    NormalizeVectorComponentsUnchecked(                                                            \
        &(vector).values[0], &(vector).values[1], &(vector).values[2])
#define PROJECTILE_LENGTH(vector)                                                                  \
    sqrtf((vector).values[0] * (vector).values[0] + (vector).values[1] * (vector).values[1] +      \
          (vector).values[2] * (vector).values[2])
/** @ghidraAddress USA: 0x800c5180 */
void UpdateRacerWeaponProjectile(RacerWeaponProjectileCandidate *object, void *previous);
#endif
