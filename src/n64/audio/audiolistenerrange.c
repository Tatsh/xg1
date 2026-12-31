#include "n64/audio/spatialsound.h"

s32 IsPointWithinAudioListenerRange(const f32 *position, f32 radius) {
    f32 nearestDistanceSquared;
    f32 distanceSquared;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    nearestDistanceSquared = radius * radius;
    for (i = 0; i < g_nActiveRaceViewportCount; i++) {
        dx = g_adAudioListenerSnapshots[i][g_nAudioSnapshotBank].targetPosition[0] - position[0];
        dy = g_adAudioListenerSnapshots[i][g_nAudioSnapshotBank].targetPosition[1] - position[1];
        dz = g_adAudioListenerSnapshots[i][g_nAudioSnapshotBank].targetPosition[2] - position[2];
        distanceSquared = dx * dx + dy * dy + dz * dz;
        if (distanceSquared < nearestDistanceSquared) {
            nearestDistanceSquared = distanceSquared;
        }
    }
    return nearestDistanceSquared < radius * radius;
}
