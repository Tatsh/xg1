#include "n64/drafts/contactorientation.h"

#include "common/vector.h"
#include "n64/drafts/trackcollisiongeometry.h"

enum { CONTACT_ORIENTATION_VELOCITY_MASK = 1u << TRACK_COLLISION_VELOCITY_CONTACT };

s32 OrientEffectFromRacerContact(RacerContactEffectCandidate *object,
                                 RacerPhysicsStateCandidate *racer) {
    f32 perpendicular[3];

    if ((racer->rearTrackContact.contactKindMask & CONTACT_ORIENTATION_VELOCITY_MASK) ||
        (racer->frontTrackContact.contactKindMask & CONTACT_ORIENTATION_VELOCITY_MASK)) {
        if ((racer->frontTrackContact.contactKindMask & CONTACT_ORIENTATION_VELOCITY_MASK) &&
            racer->frontTrackContact.velocityCorrection[0] != 0.0 &&
            racer->frontTrackContact.velocityCorrection[1] != 0.0 &&
            racer->frontTrackContact.velocityCorrection[2] != 0.0) {
            object->direction[0] = racer->frontTrackContact.surfaceCorrection[0] -
                                   racer->frontTrackContact.velocityCorrection[0];
            object->direction[1] = racer->frontTrackContact.surfaceCorrection[1] -
                                   racer->frontTrackContact.velocityCorrection[1];
            object->direction[2] = racer->frontTrackContact.surfaceCorrection[2] -
                                   racer->frontTrackContact.velocityCorrection[2];
        } else if ((racer->rearTrackContact.contactKindMask & CONTACT_ORIENTATION_VELOCITY_MASK) &&
                   racer->rearTrackContact.velocityCorrection[0] != 0.0 &&
                   racer->rearTrackContact.velocityCorrection[1] != 0.0 &&
                   racer->rearTrackContact.velocityCorrection[2] != 0.0) {
            object->direction[0] = racer->rearTrackContact.surfaceCorrection[0] -
                                   racer->rearTrackContact.velocityCorrection[0];
            object->direction[1] = racer->rearTrackContact.surfaceCorrection[1] -
                                   racer->rearTrackContact.velocityCorrection[1];
            object->direction[2] = racer->rearTrackContact.surfaceCorrection[2] -
                                   racer->rearTrackContact.velocityCorrection[2];
        } else {
            return 0;
        }
        if (object->direction[0] == 0.0 && object->direction[1] == 0.0 &&
            object->direction[2] == 0.0) {
            return 0;
        }
        NormalizeVectorComponentsUnchecked(
            &object->direction[0], &object->direction[1], &object->direction[2]);
        if (object->direction[1] == 1.0 || object->direction[1] == -1.0) {
            object->up[0] = 1.0f;
            object->up[1] = 0;
            object->up[2] = 0;
        } else {
            object->up[0] = 0;
            object->up[1] = 1.0f;
            object->up[2] = 0;
        }
        CrossProductWithXAxisFallback(object->up, object->direction, perpendicular);
        CrossProductWithXAxisFallback(perpendicular, object->direction, object->up);
        NormalizeVectorComponentsUnchecked(&object->up[0], &object->up[1], &object->up[2]);
        object->renderable.position[0] =
            racer->position[0] + object->contactOffset * object->direction[0];
        object->renderable.position[1] =
            racer->position[1] + object->contactOffset * object->direction[1];
        object->renderable.position[2] =
            racer->position[2] + object->contactOffset * object->direction[2];
        return 1;
    }
    return 0;
}
