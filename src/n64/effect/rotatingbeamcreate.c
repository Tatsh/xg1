#include "n64/effect/rotatingbeamcreate.h"

#include "common/vector.h"
#include "n64/scene/visiblescene.h"
#include "n64/track/recoveryportal.h"

typedef struct {
    f32 values[3];
} RotatingBeamSpawnVector;

void SpawnSurfaceAlignedRotatingBeam(WeaponUpdateRacerCandidate *racer,
                                     f32 surfacePoint[3],
                                     f32 segmentPoint[3]) {
    f32 normal[3], direction[3], start[3];
    RotatingBeamSpawnVector end;
    RotatingCollisionBeamUpdateView *object;
    RotatingCollisionBeamPrefix *beam;
    f32 extent;

    direction[0] = surfacePoint[0] - segmentPoint[0];
    direction[1] = surfacePoint[1] - segmentPoint[1];
    direction[2] = surfacePoint[2] - segmentPoint[2];
    direction[0] *= g_dRotatingBeamSurfaceCastScale;
    direction[1] *= g_dRotatingBeamSurfaceCastScale;
    direction[2] *= g_dRotatingBeamSurfaceCastScale;
    start[0] = surfacePoint[0] - direction[0];
    start[1] = surfacePoint[1] - direction[1];
    start[2] = surfacePoint[2] - direction[2];
    end.values[0] = surfacePoint[0] + direction[0];
    end.values[1] = surfacePoint[1] + direction[1];
    end.values[2] = surfacePoint[2] + direction[2];
    ResolveCurrentTrackSegmentCollision(start, end.values, normal);
    if (normal[0] == 0.0 && normal[1] == 0.0 && normal[2] == 0.0) {
        return;
    }
    if (g_nFinishDetectionDisabled) {
        extent = g_flRotatingBeamUnrestrictedExtent;
    } else {
        direction[0] =
            end.values[0] -
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][0];
        direction[1] =
            end.values[1] -
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][1];
        direction[2] =
            end.values[2] -
            racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][2];
        extent = DotProduct3(
            direction,
            racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample]);
        if (extent < 0.0f) {
            extent += racer->trackProbe.path.sideWidths[1];
        } else {
            extent = racer->trackProbe.path.sideWidths[0] - extent;
        }
        if (extent < g_flRotatingBeamMinimumExtent) {
            return;
        }
    }
    object = AllocateCombatEffectSlot(racer->nWeaponCode);
    if (object == 0) {
        return;
    }
    object->update = UpdateRotatingCollisionBeam;
    object->render = RenderRotatingCollisionBeam;
    object->flags |= VISIBLE_SCENE_DEFERRED;
    *(RotatingBeamSpawnVector *)object->beam.position = end;
    object->beam.surfaceNormal[0] = -normal[0];
    object->beam.surfaceNormal[1] = -normal[1];
    object->beam.surfaceNormal[2] = -normal[2];
    CrossProductWithXAxisFallback(racer->weaponAimDirection, object->beam.surfaceNormal, direction);
    CrossProductWithXAxisFallback(
        direction, object->beam.surfaceNormal, object->beam.surfaceDirection);
    NormalizeVectorComponentsUnchecked(&object->beam.surfaceNormal[0],
                                       &object->beam.surfaceNormal[1],
                                       &object->beam.surfaceNormal[2]);
    beam = &object->beam;
    BuildDirectionUpOrientationMatrixF(beam->orientation,
                                       beam->surfaceDirection[0],
                                       beam->surfaceDirection[1],
                                       beam->surfaceDirection[2],
                                       -beam->surfaceNormal[0],
                                       -beam->surfaceNormal[1],
                                       -beam->surfaceNormal[2]);
    if (g_nFinishDetectionDisabled) {
        beam->remainingFrames = ROTATING_BEAM_UNRESTRICTED_LIFETIME;
    } else {
        beam->remainingFrames = ROTATING_BEAM_RACE_LIFETIME;
    }
    beam->growthWeight = 0;
    beam->radius = 0;
    beam->angle = 0;
    beam->angularSpeed = 0;
    beam->endpointScale = g_flRotatingBeamInitialScale;
    beam->baseScale = g_flRotatingBeamInitialScale;
    beam->maximumRadius = extent * g_dRotatingBeamRadiusFraction;
    beam->gravity[0] = racer->gravity.acceleration[0];
    beam->gravity[1] = racer->gravity.acceleration[1];
    beam->gravity[2] = racer->gravity.acceleration[2];
    object->soundHandle = ROTATING_BEAM_NO_SOUND;
}
