#include "n64/effect/rotatingbeamupdate.h"

#include "common/vector.h"
#include "gu.h"
#include "n64/audio/sound.h"
#include "n64/effect/combateffect.h"
#include "n64/race/racerphysics.h"

void UpdateRotatingCollisionBeam(RotatingCollisionBeamUpdateView *object, void *previous) {
    f32 transform[4][4], blastDirection[4], scratch[3], direction[3], endpoint[3];
    f32 length, distance;
    s32 i;
    RotatingCollisionBeamPrefix *beam = &object->beam;

    if (--beam->remainingFrames == 0) {
        if (object->soundHandle >= 0) {
            ClearSoundEffectUserData(object->soundHandle);
            object->soundHandle = ROTATING_BEAM_NO_SOUND;
        }
        g_nCombatEffectRemovalRequested = ROTATING_BEAM_REMOVE;
        return;
    }
    beam->growthWeight += ROTATING_BEAM_GROWTH_STEP;
    if (beam->growthWeight > ROTATING_BEAM_FULL_GROWTH) {
        beam->growthWeight = ROTATING_BEAM_FULL_GROWTH;
    }
    beam->angularSpeed = InterpolateFloatWith4096Weight(
        g_flRotatingBeamAngularSpeedStart, g_flRotatingBeamAngularSpeedEnd, beam->growthWeight);
    beam->radius = InterpolateFloatWith4096Weight(0.0f, beam->maximumRadius, beam->growthWeight);
    beam->endpointScale = InterpolateFloatWith4096Weight(
        g_flRotatingBeamEndpointScaleStart, g_flRotatingBeamEndpointScaleEnd, beam->growthWeight);
    beam->angle += beam->angularSpeed;
    beam->baseScale += g_dRotatingBeamBaseScaleStep;
    if (beam->baseScale > g_dRotatingBeamMaximumBaseScale) {
        beam->baseScale = g_flRotatingBeamMaximumBaseScale;
    }
    scratch[0] = beam->radius;
    scratch[1] = g_flRotatingBeamCollisionHeight;
    scratch[2] = 0.0f;
    BuildScaleMatrix4x4(transform, beam->baseScale, beam->baseScale, beam->baseScale);
    TransformPointByAffineMatrix(transform, scratch, direction);
    TransformPointByAffineMatrix(beam->orientation, direction, scratch);
    BuildYRotationMatrixDegrees(transform, beam->angle);
    TransformPointByAffineMatrix(transform, scratch, direction);
    endpoint[0] = direction[0] + object->beam.position[0];
    endpoint[1] = direction[1] + object->beam.position[1];
    endpoint[2] = direction[2] + object->beam.position[2];
    length = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                             direction[2] * direction[2]);
    guNormalize(&direction[0], &direction[1], &direction[2]);
    for (i = 0; i < g_nCollisionRacerLimit; ++i) {
        RacerPhysicsStateCandidate *racer = &g_adRacerPhysicsStates[i];

        scratch[0] = racer->chassisEndpoints[0][0] - object->beam.position[0];
        scratch[1] = racer->chassisEndpoints[0][1] - object->beam.position[1];
        scratch[2] = racer->chassisEndpoints[0][2] - object->beam.position[2];
        distance = DotProduct3(scratch, direction);
        if ((distance < 0.0) | (distance > length)) {
            continue;
        }
        scratch[0] = direction[0] * distance + object->beam.position[0];
        scratch[1] = direction[1] * distance + object->beam.position[1];
        scratch[2] = direction[2] * distance + object->beam.position[2];
        /* An in-range miss changes the direction used for later racers. */
        direction[0] = racer->chassisEndpoints[0][0] - scratch[0];
        direction[1] = racer->chassisEndpoints[0][1] - scratch[1];
        direction[2] = racer->chassisEndpoints[0][2] - scratch[2];
        distance = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                   direction[2] * direction[2]);
        if (distance < g_dRotatingBeamCollisionRadius) {
            beam->remainingFrames = ROTATING_BEAM_COLLIDED_LIFETIME;
            /* The blast constructor reads only elements one through three. */
            blastDirection[1] = beam->gravity[0];
            blastDirection[2] = beam->gravity[1];
            blastDirection[3] = beam->gravity[2];
            CreateSpinningAreaBlast(endpoint, blastDirection, 0, ROTATING_BEAM_BLAST_KIND);
            break;
        }
    }
    if (g_nCombatEffectRemovalRequested == 0) {
        UpdateObjectProxSfx(
            ROTATING_BEAM_PROXIMITY_SOUND, object->beam.position, &object->soundHandle);
    }
}
