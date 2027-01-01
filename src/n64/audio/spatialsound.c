#include "n64/audio/spatialsound.h"

s32 CalculateSpatialSoundParameters(f32 x,
                                    f32 y,
                                    f32 z,
                                    f32 velocityX,
                                    f32 velocityY,
                                    f32 velocityZ,
                                    f32 *pitchMultiplier,
                                    s32 *volumeFixed16,
                                    s32 *pan,
                                    s32 *effectsMix,
                                    s32 listenerIndex) {
    f32 direction[3];
    f32 relativeVelocity[3];
    f32 forward[3];
    f32 up[3];
    f32 right[3];
    AudioListenerSnapshot *listener;
    s32 spatialize;
    s32 i;
    f32 distance;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 candidateDistance;
    f32 pitch;
    f32 radialVelocity;
    f32 adjustedPitch;
    f32 side;
    f32 position;

    listener = 0;
    distance = g_flSpatialSoundSearchDistance;
    spatialize = 1;
    if (listenerIndex < 0 || listenerIndex >= g_nActiveRaceViewportCount) {
        for (i = 0; i < g_nActiveRaceViewportCount; i++) {
            dx = g_adAudioListenerSnapshots[i][g_nAudioSnapshotBank].targetPosition[0] - x;
            dy = g_adAudioListenerSnapshots[i][g_nAudioSnapshotBank].targetPosition[1] - y;
            dz = g_adAudioListenerSnapshots[i][g_nAudioSnapshotBank].targetPosition[2] - z;
            candidateDistance = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
            if (candidateDistance < distance) {
                listener = &g_adAudioListenerSnapshots[i][g_nAudioSnapshotBank];
                listenerIndex = i;
                distance = candidateDistance;
                direction[0] = dx;
                direction[1] = dy;
                direction[2] = dz;
            }
        }
    } else {
        listener = &g_adAudioListenerSnapshots[listenerIndex][g_nAudioSnapshotBank];
        direction[0] = listener->attachedPosition[0] - x;
        direction[1] = listener->attachedPosition[1] - y;
        direction[2] = listener->attachedPosition[2] - z;
        if (__builtin_fabsf(direction[0]) + __builtin_fabsf(direction[1]) +
                __builtin_fabsf(direction[2]) >
            g_dSpatialSoundAttachedTolerance) {
            direction[0] = listener->targetPosition[0] - x;
            direction[1] = listener->targetPosition[1] - y;
            direction[2] = listener->targetPosition[2] - z;
            distance = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                       direction[2] * direction[2]);
        } else {
            spatialize = 0;
        }
    }
    if (spatialize) {
        if ((!listener) | (distance >= g_flSpatialSoundCutoffDistance)) {
            *volumeFixed16 = 0;
            return 0;
        }
        *volumeFixed16 *= g_dSpatialSoundUnity - (f64)(distance * g_flSpatialSoundDistanceScale);
        relativeVelocity[0] = listener->velocity.values[0] - velocityX;
        relativeVelocity[1] = listener->velocity.values[1] - velocityY;
        relativeVelocity[2] = listener->velocity.values[2] - velocityZ;
        NormalizeVectorComponentsOrZero(&direction[0], &direction[1], &direction[2]);
        radialVelocity = DotProduct3(direction, relativeVelocity);
        pitch =
            SPATIAL_SOUND_MIN(g_dSpatialSoundUnity - radialVelocity * g_dSpatialSoundDopplerScale,
                              g_dSpatialSoundDopplerMaximum) <= g_dSpatialSoundDopplerMinimum ?
                g_flSpatialSoundDopplerMinimum :
                SPATIAL_SOUND_MIN(g_dSpatialSoundUnity -
                                      radialVelocity * g_dSpatialSoundDopplerScale,
                                  g_dSpatialSoundDopplerMaximum);
        adjustedPitch = *pitchMultiplier * pitch;
        *pitchMultiplier = SPATIAL_SOUND_MIN(adjustedPitch, g_dSpatialSoundPitchMaximum) <=
                                   g_dSpatialSoundPitchMinimum ?
                               g_flSpatialSoundPitchMinimum :
                               SPATIAL_SOUND_MIN(adjustedPitch, g_dSpatialSoundPitchMaximum);
        forward[0] = listener->targetPosition[0] - listener->eyePosition[0];
        forward[1] = listener->targetPosition[1] - listener->eyePosition[1];
        forward[2] = listener->targetPosition[2] - listener->eyePosition[2];
        up[0] = listener->upVector[0];
        up[1] = listener->upVector[1];
        up[2] = listener->upVector[2];
        CrossProductWithXAxisFallback(forward, up, right);
        NormalizeVectorComponentsOrZero(&right[0], &right[1], &right[2]);
        side = DotProduct3(direction, right);
    } else {
        side = 0;
    }
    position = *pan - side * g_flSpatialSoundPanScale;
    *pan = SPATIAL_SOUND_MAX(
        SPATIAL_SOUND_MIN(position +
                              g_abAudioListenerPanOffsets[g_nSplitScreenLayout][listenerIndex],
                          g_flSpatialSoundPanMaximum),
        0.0f);
    *effectsMix = 0;
    return 1;
}
