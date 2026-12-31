#include "common/vector.h"
#include "n64/graphics/lighting.h"
#include "n64/graphics/raceviewport.h"
#include "n64/resource/levelresources.h"

enum { AMBIENT_NEUTRAL_COMPONENT = 128, AMBIENT_FIRST_PLANE = 1 };

void InterpolateTrackAmbientColorAtPosition(
    PairedLightingState *lighting, f32 x, f32 y, f32 z, void *unusedRacer) {
    f32 relative[3], normal[3];
    f32 firstDistance, secondDistance, difference, fraction;
    TrackAmbientColorPlane *first, *second;
    s32 index, candidate;
    s32 red, green, blue;

    if (!g_pLevelRuntime->dataRoot->ambientColorPlanes) {
        lighting->ambientPlaneIndex = 0;
        lighting->lightSets[g_nViewportMatrixBank].a.l.col[0] = AMBIENT_NEUTRAL_COMPONENT;
        lighting->lightSets[g_nViewportMatrixBank].a.l.col[1] = AMBIENT_NEUTRAL_COMPONENT;
        lighting->lightSets[g_nViewportMatrixBank].a.l.col[2] = AMBIENT_NEUTRAL_COMPONENT;
        lighting->lightSets[g_nViewportMatrixBank].a.l.colc[0] = AMBIENT_NEUTRAL_COMPONENT;
        lighting->lightSets[g_nViewportMatrixBank].a.l.colc[1] = AMBIENT_NEUTRAL_COMPONENT;
        lighting->lightSets[g_nViewportMatrixBank].a.l.colc[2] = AMBIENT_NEUTRAL_COMPONENT;
        return;
    }
    first = &g_pLevelRuntime->dataRoot->ambientColorPlanes[lighting->ambientPlaneIndex];
    relative[0] = x - first->origin[0];
    relative[1] = y - first->origin[1];
    relative[2] = z - first->origin[2];
    normal[0] = first->normal[0];
    normal[1] = first->normal[1];
    normal[2] = first->normal[2];
    firstDistance = DotProduct3(relative, normal);
    if (firstDistance >= 0.0f) {
        index = lighting->ambientPlaneIndex;
        secondDistance = firstDistance;
        second = first;
        while (secondDistance >= 0.0f) {
            lighting->ambientPlaneIndex = index;
            firstDistance = secondDistance;
            first = second;
            candidate = index + 1;
            if (candidate == g_pLevelRuntime->dataRoot->ambientColorLastIndex + 1) {
                candidate = AMBIENT_FIRST_PLANE;
            }
            index = candidate;
            second = &g_pLevelRuntime->dataRoot->ambientColorPlanes[index];
            relative[0] = x - second->origin[0];
            relative[1] = y - second->origin[1];
            relative[2] = z - second->origin[2];
            normal[0] = second->normal[0];
            normal[1] = second->normal[1];
            normal[2] = second->normal[2];
            secondDistance = DotProduct3(relative, normal);
        }
    } else {
        index = lighting->ambientPlaneIndex;
        while (firstDistance < 0.0f) {
            secondDistance = firstDistance;
            second = first;
            candidate = index - 1;
            if (!candidate) {
                candidate = g_pLevelRuntime->dataRoot->ambientColorLastIndex;
            }
            index = candidate;
            lighting->ambientPlaneIndex = index;
            first = &g_pLevelRuntime->dataRoot->ambientColorPlanes[index];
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
    red = (second->color[0] - first->color[0]) * fraction + first->color[0];
    green = (second->color[1] - first->color[1]) * fraction + first->color[1];
    blue = (second->color[2] - first->color[2]) * fraction + first->color[2];
    lighting->lightSets[g_nViewportMatrixBank].a.l.col[0] = red;
    lighting->lightSets[g_nViewportMatrixBank].a.l.col[1] = green;
    lighting->lightSets[g_nViewportMatrixBank].a.l.col[2] = blue;
    lighting->lightSets[g_nViewportMatrixBank].a.l.colc[0] = red;
    lighting->lightSets[g_nViewportMatrixBank].a.l.colc[1] = green;
    lighting->lightSets[g_nViewportMatrixBank].a.l.colc[2] = blue;
}
