#ifndef XG1_N64_SCOREPICKUPSTATE_H
#define XG1_N64_SCOREPICKUPSTATE_H

/**
 * @file
 * State shared by static and dropped score pickups.
 */

#include "n64/frontend/wavingartwork.h"

/** Racer physics state referenced during temporary collection exclusion. */
struct RacerPhysicsStateCandidate;

/** Pickup lifecycle phases and full fade/growth progress. */
enum {
    SCORE_PICKUP_AVAILABLE = 0,      /*!< Visible and available for racer or weapon contact. */
    SCORE_PICKUP_COLLECTED = 1,      /*!< Full-size artwork fading after collection or a hit. */
    SCORE_PICKUP_HIDDEN = 2,         /*!< Invisible while the respawn timer advances. */
    SCORE_PICKUP_GROWING = 3,        /*!< Artwork growing and fading in towards availability. */
    SCORE_PICKUP_EXPIRING = 4,       /*!< Artwork shrinking and fading out. */
    SCORE_PICKUP_FULL_PROGRESS = 256 /*!< Fully grown or opaque phase-progress value. */
};

/** Complete 44-byte pickup state shared by static and dropped collectible objects.
 * Direction/up vectors establish the artwork basis; rendering normalises them with the
 * documented degenerate-vector fallbacks. Visible phases require a valid artwork allocation.
 */
typedef struct {
    f32 forwardDirection[3]; /*!< Orientation direction supplied to the artwork matrix builder. */
    f32 upVector[3];         /*!< Orientation up vector supplied to the artwork matrix builder. */
    WavingArtworkPanel *artwork; /*!< Shared writable panel; hidden rendering does not use it. */
    s32 phase;         /*!< Lifecycle phase; unrecognised values render the available appearance. */
    s32 phaseProgress; /*!< Age/hidden ticks, or fade/growth progress normally zero through 256. */
    struct RacerPhysicsStateCandidate
        *excludedRacer;  /*!< Temporarily excluded collector, or null. */
    s32 exclusionFrames; /*!< Updates remaining while excludedRacer is set. */
} ScorePickupState;

#endif
