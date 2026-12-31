#ifndef XG1_SAVEPROFILE_H
#define XG1_SAVEPROFILE_H

#include "n64/race/racerphysics.h"
#include "n64/save/trackrecords.h"

typedef struct ResultsDriverProfilePrefixCandidate {
    s32 points;
    s32 controllerIndex;
    s32 vehicleIndex;
    u8 finishPlaceCounts[8];
    u8 resultRating;
    char name[SAVE_NAME_CHARACTERS + 1];
    s32 nameConfirmed;
    s32 humanControlled;
} ResultsDriverProfilePrefixCandidate;

typedef union {
    RacerPhysicsInputMapping actions;
    u32 buttons[9];
} SelectionControlBindings;

/* Full stride is proven; the ninth action binding remains unfinished. */
struct SelectionProfilePrefixCandidate {
    ResultsDriverProfilePrefixCandidate identity;
    SelectionControlBindings bindings;
};

typedef struct SelectionProfilePrefixCandidate DriverSaveProfileCandidate;

#endif
