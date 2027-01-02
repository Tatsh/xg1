#ifndef XG1_SAVEPROFILE_H
#define XG1_SAVEPROFILE_H

/**
 * @file
 * Driver profile stored in the game save for local players, AI racers, and tournament entrants.
 */

#include "n64/race/racerphysics.h"
#include "n64/save/trackrecords.h"

/** Identity and results of a driver, the first 0x28 bytes of a driver profile. */
typedef struct ResultsDriverProfilePrefixCandidate {
    s32 points;              /*!< Points of the current series or tournament, at 0x0. */
    s32 controllerIndex;     /*!< Controller port of the driver, or an unassigned value, at 0x4. */
    s32 vehicleIndex;        /*!< Selected vehicle, indexing the per-vehicle tables, at 0x8. */
    u8 finishPlaceCounts[8]; /*!< Number of finishes in each place of the series, at 0xc. */
    /** Rating from 1 through 4, set on the second-placed profile of a two-racer result from the
     * health of the winner and cleared when a tournament begins, at 0x14. */
    u8 resultRating;
    char name[SAVE_NAME_CHARACTERS + 1]; /*!< Terminated name of the driver, at 0x15. */
    s32 nameConfirmed;   /*!< Non-zero once name entry for a result has finished, at 0x20. */
    s32 humanControlled; /*!< Non-zero for a driver played from a controller, at 0x24. */
} ResultsDriverProfilePrefixCandidate;

/** Button bindings of a driver, read by action or as nine button words. */
typedef union {
    RacerPhysicsInputMapping actions; /*!< Bindings by racer action. */
    u32 buttons[9];                   /*!< The same bindings as nine button masks. */
} SelectionControlBindings;

/** Driver profile of 0x4c bytes.
 * Full stride is proven; the ninth action binding remains unfinished. */
struct SelectionProfilePrefixCandidate {
    ResultsDriverProfilePrefixCandidate identity; /*!< Identity and results, at 0x0. */
    SelectionControlBindings bindings;            /*!< Button bindings, at 0x28. */
};

/** Driver profile as stored in the game save. */
typedef struct SelectionProfilePrefixCandidate DriverSaveProfileCandidate;

#endif
