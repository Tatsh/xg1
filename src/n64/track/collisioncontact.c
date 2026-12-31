#include "n64/race/racer.h"

void ResetCollisionContact(RacerMovementContactCandidate *contact) {
    contact->velocityCorrection[0] = 0.0f;
    contact->velocityCorrection[1] = 0.0f;
    contact->velocityCorrection[2] = 0.0f;
    contact->surfaceCorrection[0] = 0.0f;
    contact->surfaceCorrection[1] = 0.0f;
    contact->surfaceCorrection[2] = 0.0f;
    contact->kind = RACER_CONTACT_NONE;
    contact->contactKindMask = 0;
}
