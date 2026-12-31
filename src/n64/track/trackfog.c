#include "n64/track/trackfog.h"

#include "common/vector.h"
#include "n64/resource/levelresources.h"

void InterpolateTrackFogAtCamera(RaceViewportCameraCandidate *camera) {
    f32 relative[3], normal[3];
    f32 firstDistance, secondDistance, difference, fraction;
    f32 x, y, z;
    TrackFogPlane *first, *second;
    s32 index;
    s32 nextIndex;
    s32 previousIndex;

    if (!g_pLevelRuntime->dataRoot->fogPlanes) {
        camera->farClipDistance = TRACK_FOG_DEFAULT_FAR_CLIP;
        camera->fogStart = TRACK_FOG_DEFAULT_START;
        camera->fogColor[0] = 0;
        camera->fogColor[1] = 0;
        camera->fogColor[2] = TRACK_FOG_DEFAULT_BLUE;
        return;
    }
    first = &g_pLevelRuntime->dataRoot->fogPlanes[camera->fogPlaneIndex];
    x = camera->view.eyePosition[0];
    y = camera->view.eyePosition[1];
    z = camera->view.eyePosition[2];
    relative[0] = x - first->origin[0];
    relative[1] = y - first->origin[1];
    relative[2] = z - first->origin[2];
    normal[0] = first->normal[0];
    normal[1] = first->normal[1];
    normal[2] = first->normal[2];
    firstDistance = DotProduct3(relative, normal);
    if (firstDistance >= 0.0f) {
        index = camera->fogPlaneIndex;
        secondDistance = firstDistance;
        second = first;
        while (secondDistance >= 0.0f) {
            camera->fogPlaneIndex = index;
            firstDistance = secondDistance;
            first = second;
            nextIndex = index + 1;
            if (nextIndex == g_pLevelRuntime->dataRoot->fogLastIndex + 1) {
                nextIndex = TRACK_FOG_FIRST_PLANE;
            }
            index = nextIndex;
            second = &g_pLevelRuntime->dataRoot->fogPlanes[index];
            relative[0] = x - second->origin[0];
            relative[1] = y - second->origin[1];
            relative[2] = z - second->origin[2];
            normal[0] = second->normal[0];
            normal[1] = second->normal[1];
            normal[2] = second->normal[2];
            secondDistance = DotProduct3(relative, normal);
        }
    } else {
        index = camera->fogPlaneIndex;
        while (firstDistance < 0.0f) {
            secondDistance = firstDistance;
            second = first;
            previousIndex = index - 1;
            if (!previousIndex) {
                previousIndex = g_pLevelRuntime->dataRoot->fogLastIndex;
            }
            index = previousIndex;
            camera->fogPlaneIndex = index;
            first = &g_pLevelRuntime->dataRoot->fogPlanes[index];
            relative[0] = x - first->origin[0];
            relative[1] = y - first->origin[1];
            relative[2] = z - first->origin[2];
            normal[0] = first->normal[0];
            normal[1] = first->normal[1];
            normal[2] = first->normal[2];
            firstDistance = DotProduct3(relative, normal);
        }
    }
    difference = firstDistance - secondDistance;
    if (difference != 0) {
        fraction = firstDistance / difference;
    } else {
        fraction = 0;
    }
    camera->farClipDistance =
        (second->farClipDistance - first->farClipDistance) * fraction + first->farClipDistance;
    camera->fogStart = (second->fogStart - first->fogStart) * fraction + first->fogStart;
    camera->fogColor[0] = (second->color[0] - first->color[0]) * fraction + first->color[0];
    camera->fogColor[1] = (second->color[1] - first->color[1]) * fraction + first->color[1];
    camera->fogColor[2] = (second->color[2] - first->color[2]) * fraction + first->color[2];
}
