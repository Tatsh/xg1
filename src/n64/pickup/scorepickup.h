#ifndef XG1_SCOREPICKUP_H
#define XG1_SCOREPICKUP_H

/**
 * @file
 * Static and dropped score pickups, their update and render callbacks, and the shared pickup
 * artwork.
 */

#include "n64/frontend/wavingartwork.h"
#include "n64/pickup/scorepickuprender.h"
#include "n64/race/camera.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/scene.h"

/** Static score pickup placed by the track scene. */
typedef struct StaticScoreCollectible StaticScoreCollectible;

/** Incomplete static collectible view with a verified 84-byte scene-object extent.
 * The four bytes at 0x08 and 0x24 remain unreconstructed storage.
 */
struct StaticScoreCollectible {
    void (*update)(StaticScoreCollectible *object, void *previous); /*!< Scene update callback. */
    void (*render)(const RacerCameraState *camera,
                   StaticScoreCollectible *object,
                   s32 bufferIndex); /*!< Scene render callback. */
    u8 unrecovered08[4];             /*!< Unreconstructed scene-list bytes at 0x08 through 0x0b. */
    SceneObject *next;               /*!< Next scene object in the scene-list chain. */
    f32 position[3];                 /*!< World XYZ position at offset 0x10. */
    void *displayListStart;  /*!< First alternate graphics command emitted for this object. */
    u32 renderFlags;         /*!< Scene renderer visibility flags at offset 0x20. */
    u8 unrecovered24[4];     /*!< Unreconstructed subtype bytes at 0x24 through 0x27. */
    ScorePickupState pickup; /*!< Complete pickup state beginning at offset 0x28. */
};

/** Static score-pickup allocation and artwork values recovered from the ROM. */
enum {
    STATIC_SCORE_COLLECTIBLE_BYTES = 84, /*!< Size passed to the scene allocator. */
    STATIC_SCORE_RENDER_FLAGS = 1,       /*!< Enable ordinary scene rendering. */
    SCORE_PICKUP_ARTWORK_WIDTH = 256,    /*!< Artwork texture width in texels. */
    SCORE_PICKUP_ARTWORK_HEIGHT = 128    /*!< Artwork texture height in texels. */
};

/** Initial artwork phase rates for static score pickups. */
#define SCORE_PICKUP_ARTWORK_PHASE_RATE 1.0f
/** Initial artwork displacement scale for static score pickups. */
#define SCORE_PICKUP_ARTWORK_DISPLACEMENT_SCALE 1.8f

/** Incomplete dropped collectible view with a verified 624-byte pool stride.
 * The subtype and pool-tail ranges require reconstruction before allocating this view.
 */
typedef struct DroppedScoreCollectible DroppedScoreCollectible;

/** Dropped score pickup in the combat-effect pool, with a 624-byte stride. */
struct DroppedScoreCollectible {
    ScorePickupState pickup; /*!< Complete pickup state at the object base. */
    u8 unknown2C[540];       /*!< Unreconstructed subtype bytes at offsets 0x02c through 0x247. */
    f32 position[3];         /*!< World XYZ position at offset 0x248. */
    void *displayListStart;  /*!< First alternate graphics command emitted for this object. */
    u16 renderFlags;         /*!< Pool visibility flags at offset 0x258. */
    s16 poolKind;            /*!< Effect code assigned by the pool allocator. */
    DroppedScoreCollectible *next; /*!< Active or free combat-effect successor. */
    void (*update)(DroppedScoreCollectible *object, void *previous); /*!< Update callback. */
    void (*render)(const RacerCameraState *camera,
                   DroppedScoreCollectible *object,
                   s32 bufferIndex); /*!< Render callback. */
    u8 unknownPoolTail[8]; /*!< Unreconstructed pool bytes at offsets 0x268 through 0x26f. */
};

/** Dropped-score allocation, timing, and blast values from the ROM. */
enum {
    DROPPED_SCORE_POOL_KIND = 61,         /*!< Combat-effect pool code. */
    DROPPED_SCORE_MINIMUM_GAP_TICKS = 60, /*!< Strictly more than this many ticks between drops. */
    DROPPED_SCORE_RENDER_FLAGS = 1,       /*!< Enable ordinary effect rendering. */
    DROPPED_SCORE_OWNER_EXCLUSION_TICKS = 300, /*!< Initial exclusion duration for the owner. */
    DROPPED_SCORE_LIFETIME_TICKS = 600, /*!< Available updates before a dropped pickup expires. */
    DROPPED_SCORE_BLAST_OPACITY = 255,  /*!< Blast call's unused opacity argument. */
    DROPPED_SCORE_BLAST_KIND = 12       /*!< Blast source kind forwarded to the effect slot. */
};

/** Advance a dropped pickup and remove it after its terminal hidden phase.
 * @param object Writable dropped pickup with initialised placement and artwork.
 * @param previous Unused previous-list object.
 * @ghidraAddress USA: 0x80104aa8
 */
void UpdateDroppedRacerScorePickup(DroppedScoreCollectible *object, void *previous);

/** Record the alternate command cursor and render a dropped pickup.
 * @param camera Readable camera whose eyePosition supplies the relative origin.
 * @param object Writable existing pool object with initialised pickup and position.
 * @param bufferIndex Scene-matrix bank, zero or one.
 * @pre RenderScorePickupArtwork's storage and arithmetic requirements apply.
 * @ghidraAddress USA: 0x80104b18
 */
void RenderDroppedRacerScorePickup(const RacerCameraState *camera,
                                   DroppedScoreCollectible *object,
                                   s32 bufferIndex);

/** Record the alternate command cursor and render a static pickup.
 * @param camera Readable camera whose eyePosition supplies the relative origin.
 * @param object Writable existing scene object with initialised pickup and position.
 * @param bufferIndex Scene-matrix bank, zero or one.
 * @pre RenderScorePickupArtwork's storage and arithmetic requirements apply.
 * @ghidraAddress USA: 0x8010493c
 */
void RenderStaticScoreCollectible(const RacerCameraState *camera,
                                  StaticScoreCollectible *object,
                                  s32 bufferIndex);

/** Advance phase timers, animate artwork, detect collection/hits, and expire owner exclusion.
 * Available pickups grant score and capped health on racer contact; shots and beams trigger
 * collection effects. Hidden pickups wait for respawn; growing and fading phases advance
 * their progress. Exclusion decrements independently of the phase when its racer is set.
 * @param state Writable complete pickup state with valid artwork while visible.
 * @param position Readable XYZ position used for contact and impact tests.
 * @pre Artwork, racer/weapon pools, simulation tick, and sound/effect services are initialised.
 * @ghidraAddress USA: 0x80104b48
 */
void UpdateScorePickupState(ScorePickupState *state, f32 position[3]);

/** Advance the pickup state embedded in an existing static scene object.
 * @param object Writable existing object with initialised pickup and world position.
 * @param previous Unused scene-list callback argument.
 * @pre UpdateScorePickupState's service and storage requirements apply.
 * @ghidraAddress USA: 0x80104914
 */
void UpdateStaticScoreCollectible(StaticScoreCollectible *object, void *previous);

/** Shared score-pickup artwork allocation, or null after resetting the cached pointer.
 * @ghidraAddress USA: 0x801101d0
 */
extern WavingArtworkPanel *g_pSharedScorePickupArtwork;

/** Clear the shared artwork pointer without releasing its resource allocation.
 * @ghidraAddress USA: 0x801045d8
 */
void ResetSharedScorePickupArtwork(void);

#endif
