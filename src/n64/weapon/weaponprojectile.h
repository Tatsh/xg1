#ifndef XG1_N64_WEAPONPROJECTILE_H
#define XG1_N64_WEAPONPROJECTILE_H

/**
 * @file
 * Layout, guidance constants, vector helper macros, and the update callback of racer weapon
 * projectiles.
 */

#include "common/random.h"
#include "gu.h"
#include "math.h"
#include "n64/audio/sound.h"
#include "n64/effect/combateffect.h"
#include "n64/race/racerphysics.h"
#include "n64/scene/lensflare.h"

/** Trail history dimensions and guided formation membership. */
enum {
    PROJECTILE_TRAIL_POINT_CAPACITY = 16, /*!< Position and normal samples in the trail ring. */
    PROJECTILE_TRAIL_SIDES = 3,           /*!< Normal vectors generated around each trail sample. */
    PROJECTILE_FORMATION_COUNT = 5        /*!< Projectile pointers in a guided formation. */
};
/** Three floating-point components assigned together by projectile geometry code. */
typedef struct {
    f32 values[3]; /*!< XYZ components in world units or a documented vector space. */
} ProjectileVector3;
/** Incomplete projectile view; complete pool allocations have a 624-byte stride. */
typedef struct RacerWeaponProjectileCandidate RacerWeaponProjectileCandidate;
/** Incomplete formation prefix; do not allocate or stride formation objects. */
typedef struct {
    TrackPathProbeCandidate path; /*!< Shared sampled path frame and branch traversal state. */
    f32 velocity[3];              /*!< Shared per-update world displacement. */
    RacerWeaponProjectileCandidate
        *projectiles[PROJECTILE_FORMATION_COUNT]; /*!< Members or null. */
} ProjectileFormationPrefixCandidate;
/**
 * Incomplete 620-byte view of a 624-byte combat pool slot; do not allocate or stride slots.
 * The halfword at 0x232 remains unfinished. Alignment before position is implicit in C.
 */
struct RacerWeaponProjectileCandidate {
    ProjectileVector3 velocity;        /*!< World displacement added during movement updates. */
    ProjectileVector3 trailUp;         /*!< Trail-frame up vector, initialised from the owner. */
    Gfx *model;                        /*!< Kind-specific model display list. */
    RacerPhysicsStateCandidate *owner; /*!< Launching racer, used for targeting and sound. */
    Vtx *cachedTrailVertices; /*!< Trail vertex bank generated for the cached render buffer. */
    ProjectileVector3 trailPositions[PROJECTILE_TRAIL_POINT_CAPACITY]; /*!< World history ring. */
    s16 trailNormals[PROJECTILE_TRAIL_SIDES][PROJECTILE_TRAIL_POINT_CAPACITY]
                    [3];  /*!< Scaled XYZ normals. */
    Gfx *trailMaterial;   /*!< Texture commands applied to trail geometry. */
    s32 activePathSample; /*!< Owner path sample copied at launch and advanced by guided motion. */
    s32 pathNodes[2];     /*!< Adjacent path-node indices used by guided motion. */
    RacerPhysicsStateCandidate *target;            /*!< Homing target, or null while searching. */
    ProjectileFormationPrefixCandidate *formation; /*!< Shared guided controller, or null. */
    f32 trailMaximumRadius; /*!< World-space radius at which trail growth restarts. */
    f32 trailRadiusStep;    /*!< Radius increment per generated trail sample. */
    f32 trailRadiusRestart; /*!< Negative restart increment after the maximum radius. */
    s16 trailAngle;         /*!< Current binary angle around the trail axis. */
    s16 trailAngleStep;     /*!< Signed binary-angle increment per trail update. */
    s16 updateTrail;        /*!< Toggled trail-update phase; selected kinds force it to one. */
    s16 trailPointCount;    /*!< Active history count, at most PROJECTILE_TRAIL_POINT_CAPACITY. */
    s16 trailWriteIndex;    /*!< Current ring slot, wrapped against trailPointCount. */
    u8 unrecovered232[2];   /*!< Unfinished halfword at 0x232; direct accesses remain unproven. */
    s16 kind;               /*!< Weapon effect code or projectile lifecycle sentinel. */
    s16 lifetime;           /*!< Remaining active or fading updates. */
    s16 excludedRacerMask;  /*!< Racer bits excluded from collision and explosion checks. */
    s16 targetSearchTicks;  /*!< Remaining homing acquisition updates. */
    s16 impactDelay;        /*!< Initial updates before selected collision checks. */
    s16 formationIndex;     /*!< Index of this member in formation->projectiles. */
    s16 trackingSoundTicks; /*!< Elapsed homing sound ticks, or -1 when owner sound is disabled. */
    s16 cachedTrailBufferIndex; /*!< Render bank for cachedTrailVertices, or -1 before rendering. */
    s16 lensFlareIndex;         /*!< Reusable flare index, or -1 after acquisition failure. */
    ProjectileVector3
        position;     /*!< Current world position shared with pool visibility and sound. */
    Gfx *displayList; /*!< Deferred display list published by the render callback. */
    u16 flags;        /*!< Shared combat visibility and deferred-render masks. */
    s16 poolKind;     /*!< Allocation code retained independently of the mutable projectile kind. */
    void *next;       /*!< Successor in the heterogeneous combat-effect list. */
    void (*update)(RacerWeaponProjectileCandidate *,
                   void *); /*!< Object and predecessor callback. */
    void (*render)(RacerCameraState *,
                   RacerWeaponProjectileCandidate *,
                   s32); /*!< Camera, object, and buffer callback. */
    s32 soundHandle;     /*!< Spatial sound handle, -1 when absent, or -2 while pending. */
};
/** Projectile families, lifetime transitions, targeting, and trail encodings. */
enum {
    PROJECTILE_EXPIRED = 999,                /*!< Terminal kind during trail fade and removal. */
    PROJECTILE_TRAIL_DISABLED = 99,          /*!< Kind that suppresses trail sample generation. */
    PROJECTILE_STRAIGHT_FIRST = 5,           /*!< First straight-flight weapon code. */
    PROJECTILE_STRAIGHT_LAST = 6,            /*!< Last straight-flight weapon code. */
    PROJECTILE_HOMING_FIRST = 7,             /*!< First racer-seeking weapon code. */
    PROJECTILE_HOMING_LAST = 11,             /*!< Last racer-seeking weapon code. */
    PROJECTILE_TRACK_IMPACT_FIRST = 12,      /*!< First track-impact projectile code. */
    PROJECTILE_TRACK_IMPACT_LAST = 16,       /*!< Last track-impact projectile code. */
    PROJECTILE_FORMATION_FIRST = 17,         /*!< First shared track-guided formation code. */
    PROJECTILE_FORMATION_LAST = 21,          /*!< Last shared track-guided formation code. */
    PROJECTILE_PROBE_RADIUS = 50,            /*!< World-unit radius of movement collision probes. */
    PROJECTILE_TARGET_SEARCH_TICKS = 120,    /*!< Initial homing acquisition interval. */
    PROJECTILE_TRACKING_SOUND_INTERVAL = 10, /*!< Updates between homing sound requests. */
    PROJECTILE_TRACKING_SAMPLE = 27,         /*!< Sound sample emitted while tracking a racer. */
    PROJECTILE_SOUND_VOLUME = 0x8000, /*!< Spatial sound volume supplied by projectile updates. */
    PROJECTILE_NO_LISTENER = -1,      /*!< Unspecified listener argument for spatial sound. */
    PROJECTILE_SOUND_NONE = -1,       /*!< Projectile has no active spatial sound. */
    PROJECTILE_SOUND_PENDING = -2,    /*!< Request initialisation of projectile spatial sound. */
    PROJECTILE_ENGINE_SOUND_SAMPLE = 25,       /*!< Sample requested for a nearby projectile. */
    PROJECTILE_ENGINE_SOUND_REFRESH_TICKS = 5, /*!< Listener-range check interval. */
    PROJECTILE_INVISIBLE = 255,           /*!< Racer transparency value excluded from targeting. */
    PROJECTILE_ANGLE_THIRD_TURN = 0x5555, /*!< Binary-angle spacing between trail normals. */
    PROJECTILE_ANGLE_MASK = 0xffff,       /*!< Binary-angle bits of one complete turn. */
    PROJECTILE_RANDOM_DIRECTIONS = 16,    /*!< Discrete trail jitter directions. */
    PROJECTILE_RANDOM_ANGLE_SHIFT = 12,   /*!< Convert a jitter choice to a binary angle. */
    PROJECTILE_RANDOM_ANGLE_MASK = 0xf000 /*!< Upper angle bits retained for trail jitter. */
};
/** Movement displacement magnitude used by projectile updates, in world units. */
#define PROJECTILE_SPEED 150.0
/** Minimum alignment with velocity for a retained homing target. */
#define PROJECTILE_LOCK_MIN_DOT 0.707
/** Maximum length of the homing steering adjustment. */
#define PROJECTILE_STEERING_LIMIT 0.05
/** Initial best target distance, in world units. */
#define PROJECTILE_SEARCH_DISTANCE 9999.0f
/** Maximum forward displacement considered during target acquisition. */
#define PROJECTILE_SEARCH_FORWARD_LIMIT 4096.0
/** Minimum directional alignment accepted during target acquisition. */
#define PROJECTILE_SEARCH_MIN_DOT 0.866
/** Ordinary racer-hit distance threshold, in world units. */
#define PROJECTILE_HIT_RADIUS 80.0f
/** Expanded racer-hit distance threshold for selected projectile kinds. */
#define PROJECTILE_ALT_HIT_RADIUS 160.0f
/** Convert signed fixed-point trigonometric results to unit components. */
#define PROJECTILE_TRIG_SCALE (1.0 / 32768.0)
/** Fixed-point scale of stored trail normals. */
#define PROJECTILE_NORMAL_SCALE 4096.0f
/** Convert trigonometric components to the trail jitter displacement. */
#define PROJECTILE_TRAIL_JITTER (10.0 / 32768.0)
/**
 * Assign a complete vector wrapper.
 * @param destination Writable ProjectileVector3 lvalue.
 * @param source Readable compatible vector value.
 */
#define PROJECTILE_COPY(destination, source) ((destination) = (source))
/**
 * Normalise a vector in place without checking its length.
 * @param vector Writable ProjectileVector3 lvalue with finite, nonzero length.
 */
#define PROJECTILE_NORMALIZE(vector)                                                               \
    NormalizeVectorComponentsUnchecked(                                                            \
        &(vector).values[0], &(vector).values[1], &(vector).values[2])
/**
 * Compute a vector length using single-precision products and square root.
 * @param vector Readable ProjectileVector3 value with finite components.
 * @return Euclidean length of the supplied vector.
 */
#define PROJECTILE_LENGTH(vector)                                                                  \
    sqrtf((vector).values[0] * (vector).values[0] + (vector).values[1] * (vector).values[1] +      \
          (vector).values[2] * (vector).values[2])
/**
 * Advance projectile flight, targeting, collision lifecycle, sound, and trail history.
 * Guided members also update their shared formation pointers when removed.
 * Terminal projectiles fade their remaining history before pool removal.
 * @param effect Writable complete pool slot with the documented projectile view.
 * @param previous Unused predecessor supplied by combat-effect traversal.
 * @pre Geometry, racers, sound, random state, and reusable flare pools are initialised.
 * @pre Vector inputs to unchecked normalisation have finite, nonzero length.
 * @pre Trail counts and indices address valid history samples and formation members.
 * @ghidraAddress USA: 0x800c5180
 */
void UpdateRacerWeaponProjectile(RacerWeaponProjectileCandidate *effect, void *previous);
#endif
