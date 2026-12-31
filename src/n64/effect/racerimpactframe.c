#include "n64/effect/racerimpactframe.h"

#include "common/vector.h"
#include "n64/race/raceinit.h"

enum {
    RACER_IMPACT_RUMBLE_FRAMES = 32,
    RACER_IMPACT_RUMBLE_RANDOM_PERIOD = 0,
    RACER_IMPACT_TRACK_CONTACT_EVENT = 4,
    RACER_IMPACT_FLASH_FRAMES = 60
};

#define RACER_IMPACT_REFERENCE_RETRY_X 0.1f
#define RACER_IMPACT_REFERENCE_START_Y 1.0f

s32 InitializeRacerImpactFrame(RacerPhysicsStateCandidate *racer,
                               RacerImpactEffectCandidate *effect) {
    f32 reference[3];
    f32 length;
    f32 correctionZ;
    s32 rearKind;
    RaceSessionDifficultyParametersCandidate *parameters;

    if (racer->impactPending) {
        effect->impactDirection.values[0] = racer->impactDirection[0];
        effect->impactDirection.values[1] = racer->impactDirection[1];
        effect->impactDirection.values[2] = racer->impactDirection[2];
        racer->impactPending = 0;
        RequestRacerControllerRumble(
            racer, RACER_IMPACT_RUMBLE_FRAMES, RACER_IMPACT_RUMBLE_RANDOM_PERIOD);
    } else if ((rearKind = racer->rearTrackContact.kind) > 0 || racer->frontTrackContact.kind > 0) {
        if (rearKind > 0) {
            effect->impactDirection.values[0] = -racer->rearTrackContact.velocityCorrection[0];
            effect->impactDirection.values[1] = -racer->rearTrackContact.velocityCorrection[1];
            correctionZ = racer->rearTrackContact.velocityCorrection[2];
        } else {
            effect->impactDirection.values[0] = -racer->frontTrackContact.velocityCorrection[0];
            effect->impactDirection.values[1] = -racer->frontTrackContact.velocityCorrection[1];
            correctionZ = racer->frontTrackContact.velocityCorrection[2];
        }
        effect->impactDirection.values[2] = -correctionZ;
        parameters = (RaceSessionDifficultyParametersCandidate *)g_pRacerNeighborResponse;
        ApplyRacerImpactDamage(
            racer, effect->impactDirection.values, -parameters->trackImpactDamage);
        racer->impactPending = 0;
        racer->raceEventFlags |= RACER_IMPACT_TRACK_CONTACT_EVENT;
    } else {
        return 0;
    }
    NormalizeVectorComponentsOrZero(&effect->impactDirection.values[0],
                                    &effect->impactDirection.values[1],
                                    &effect->impactDirection.values[2]);
    reference[0] = 0;
    reference[1] = RACER_IMPACT_REFERENCE_START_Y;
    reference[2] = 0;
    do {
        CrossProductWithXAxisFallback(
            reference, effect->impactDirection.values, effect->facingDirection.values);
        CrossProductWithXAxisFallback(effect->facingDirection.values,
                                      effect->impactDirection.values,
                                      effect->upVector.values);
        length = __builtin_sqrtf(effect->upVector.values[0] * effect->upVector.values[0] +
                                 effect->upVector.values[1] * effect->upVector.values[1] +
                                 effect->upVector.values[2] * effect->upVector.values[2]);
        reference[0] = RACER_IMPACT_REFERENCE_RETRY_X;
    } while (length == 0.0);
    NormalizeVectorComponentsUnchecked(
        &effect->upVector.values[0], &effect->upVector.values[1], &effect->upVector.values[2]);
    racer->impactFlashFrames = RACER_IMPACT_FLASH_FRAMES;
    return 1;
}
