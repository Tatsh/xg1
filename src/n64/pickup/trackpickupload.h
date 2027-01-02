#ifndef XG1_N64_TRACKPICKUPLOAD_H
#define XG1_N64_TRACKPICKUPLOAD_H

/**
 * @file
 * Scene records and the reusable pool of track pickups loaded from the level stream.
 */

#include "n64/frontend/gameoptions.h"
#include "n64/pickup/trackpickupupdate.h"
#include "n64/race/raceconfiguration.h"
#include "n64/race/racerreset.h"
#include "n64/results/presentation.h"
#include "n64/scene/sceneallocation.h"

/** Scene record length, boost sequence, initial animation, lighting, and reusable-slot values. */
enum {
    PICKUP_LOAD_RECORD_BYTES = 32,      /*!< Byte advance returned to the scene-stream parser. */
    PICKUP_LOAD_BOOST_SET = 19,         /*!< Sequence containing boost variant 55. */
    PICKUP_LOAD_VARIANT_SET_COUNT = 92, /*!< Pointer entries preceding weapon configurations. */
    PICKUP_LOAD_REUSABLE_SLOTS = 4,     /*!< Slots managed by a reusable pickup pool. */
    PICKUP_LOAD_NO_SLOT = -1,           /*!< Ordinary scene placement rather than a pool slot. */
    PICKUP_LOAD_ENABLED = 1,            /*!< Initial scene flags and reusable-record selector. */
    PICKUP_LOAD_INITIAL_SCROLL = 5,     /*!< Initial texture-coordinate scroll value. */
    PICKUP_LOAD_BEFORE_FIRST_VARIANT =
        255,                        /*!< Byte index before the first update increments it. */
    PICKUP_LOAD_RANDOM_DELAY = 200, /*!< Exclusive bound for the alternate-mode initial delay. */
    PICKUP_LOAD_DEFAULT_DELAY = 1,  /*!< Initial delay outside the alternate mode. */
    PICKUP_LOAD_AMBIENT = 128,      /*!< Ambient primary RGB components. */
    PICKUP_LOAD_AMBIENT_COPY = 96,  /*!< Ambient copied RGB components. */
    PICKUP_LOAD_LIGHT_COLOR = 255,  /*!< Primary light intensity. */
    PICKUP_LOAD_LIGHT_COPY = 192    /*!< Copied light intensity. */
};

/** Initial positive Y up-vector component. */
#define PICKUP_LOAD_INITIAL_UP 1.0f
/** Offset along the final surface normal for the orientation target, in world units. */
#define PICKUP_LOAD_ORIENTATION_OFFSET 100.0
/** Positive normal scale for signed light-direction bytes. */
#define PICKUP_LOAD_LIGHT_DIRECTION 127.0f
/** Opposing normal scale for signed light-direction bytes. */
#define PICKUP_LOAD_OPPOSITE_LIGHT_DIRECTION -127.0f

/**
 * Serialized 32-byte pickup scene record. Unread parameter ranges remain unfinished data,
 * not inferred padding. The reusable template at 0x80106da4 has reusable equal to one.
 */
typedef struct {
    u8 kind;                /*!< Scene dispatcher kind, zero for track pickups. */
    u8 variantSet;          /*!< Variant-sequence table index, zero through 91. */
    s16 offset[3];          /*!< Signed placement offsets used for the initial collision segment. */
    s32 position[3];        /*!< Base world coordinates. */
    s16 reusable;           /*!< Exactly one creates a dormant reusable pickup. */
    u8 unrecovered16[4];    /*!< Unread serialized parameters at 0x16..0x19. */
    u8 initialVariantIndex; /*!< Copied to the object, then overwritten with zero before lookup. */
    u8 unrecovered1b[5];    /*!< Unread serialized bytes at 0x1b..0x1f. */
} TrackPickupSceneRecord;

/**
 * Reusable-pool view through the full 64-byte allocation extent.
 * Shared storage at 0x24 is not reconstructed; use the scene allocator rather than
 * stack-allocating or copying this object.
 */
typedef struct {
    SceneObject scene;     /*!< Scene-list callback and successor prefix. */
    f32 position[3];       /*!< Scene position cleared by pool initialisation. */
    Gfx *displayListStart; /*!< Common scene display-list position. */
    u32 flags;             /*!< Pool initialisation selects scene flags value four. */
    u8 unrecovered24[4];   /*!< No pool-specific use established at 0x24..0x27. */
    TrackPickupCandidate *slots[PICKUP_LOAD_REUSABLE_SLOTS]; /*!< Pickup pointers at 0x28. */
    s32 nonAvailableSlotCount; /*!< Slots already non-collectible at this update, at 0x38. */
    s32 initialCounter;        /*!< Constructor writes 100 at 0x3c; no read has been identified. */
} ReusableTrackPickupPoolPrefix;

/** Reusable pool allocation, visibility, and initial counter values. */
enum {
    PICKUP_POOL_BYTES = 64,           /*!< Scene allocation size for the reusable pool. */
    PICKUP_POOL_SCENE_FLAGS = 4,      /*!< Scene renderer flags assigned at construction. */
    PICKUP_POOL_INITIAL_COUNTER = 100 /*!< Constructor value at offset 0x3c. */
};

/** Four-slot reusable pickup template. @ghidraAddress USA: 0x80106da4 */
extern const TrackPickupSceneRecord g_adReusableTrackPickupTemplate;

/** Forward distance past which a collectible is returned to the reusable pool. */
#define PICKUP_POOL_RECYCLE_DISTANCE 512.0

/**
 * Return pickups behind the lead racer to dormant slots and count non-available slots.
 * @param scene Pool scene object, containing four valid reusable pickup pointers.
 * @param previous Unused scene-list predecessor.
 * @pre The first racer has a valid rear chassis point and aim direction.
 * @ghidraAddress USA: 0x800a1048
 */
void RecyclePassedPickupPoolSlots(SceneObject *scene, SceneObject *previous);

/**
 * Variant sequences ending in -1 for restart or -2 for termination.
 * @ghidraAddress USA: 0x80106994
 */
extern s16 *g_apTrackPickupVariantSets[PICKUP_LOAD_VARIANT_SET_COUNT];

/**
 * Load a surface-aligned pickup or delegate an ordinary placement to the score-pickup loader.
 * Ordinary non-boost records can be skipped by race-mode and weapon-option filters. Allocation
 * failure still consumes a complete scene record. Reusable records install their allocated
 * object in the supplied pool slot and use a local sequence ending in -2.
 * @param record Readable complete pickup scene record with a valid variant-set index.
 * @param pool Writable pool prefix when record->reusable is one; otherwise it is unused.
 * @param slot Valid pool slot zero through three for reusable records, or -1 for ordinary records.
 * @return Scene-record byte advance, normally 32; the score-pickup path forwards its result.
 * @pre A reusable record has a valid pool and slot. Variant sequences are readable, begin with
 * a valid weapon-configuration index, and terminate with -1 or -2. Alternate-mode sequence
 * length fits positive s16. Collision, path, RNG, scene allocation, and race configuration
 * dependencies are initialised. Placement vectors and float-to-byte lighting conversions fit.
 * @ghidraAddress USA: 0x8009fc50
 */
s32 LoadTrackPickup(TrackPickupSceneRecord *record, ReusableTrackPickupPoolPrefix *pool, s32 slot);

/**
 * Create a static score collectible from a scene placement, including shared artwork setup.
 * @param record Readable placement providing offsets and base world coordinates.
 * @return Scene-record byte advance, 32, including allocation failure.
 * @ghidraAddress USA: 0x801047ec
 */
s32 CreateTrackScorePickup(const TrackPickupSceneRecord *record);

#endif
