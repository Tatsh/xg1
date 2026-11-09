#ifndef XG1_SCOREPICKUP_H
#define XG1_SCOREPICKUP_H

#include "camera.h"
#include "graphicsmemory.h"
#include "n64/scorepickuprender.h"
#include "wavingartwork.h"

/** Incomplete static collectible view with a verified 84-byte scene-object extent.
 * Scene-list and subtype ranges remain unreconstructed and must not be treated as padding.
 */
typedef struct {
    u8 unknown[16];          /*!< Unreconstructed scene-list prefix at offsets 0x00 through 0x0f. */
    f32 position[3];         /*!< World XYZ position at offset 0x10. */
    void *displayListStart;  /*!< First alternate graphics command emitted for this object. */
    u8 unknown20[8];         /*!< Unreconstructed subtype bytes at offsets 0x20 through 0x27. */
    ScorePickupState pickup; /*!< Complete pickup state beginning at offset 0x28. */
} StaticScoreCollectible;

/** Incomplete dropped collectible view with a verified 624-byte pool stride.
 * The subtype and pool-tail ranges require reconstruction before allocating this view.
 */
typedef struct {
    ScorePickupState pickup; /*!< Complete pickup state at the object base. */
    u8 unknown2C[540];       /*!< Unreconstructed subtype bytes at offsets 0x02c through 0x247. */
    f32 position[3];         /*!< World XYZ position at offset 0x248. */
    void *displayListStart;  /*!< First alternate graphics command emitted for this object. */
    u8 unknownTail[24];      /*!< Unreconstructed pool-tail bytes at offsets 0x258 through 0x26f. */
} DroppedScoreCollectible;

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
