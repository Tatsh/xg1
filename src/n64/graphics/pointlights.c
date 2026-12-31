#include "n64/graphics/pointlights.h"

void SelectStrongestLocalPointLights(PairedLightingState *lighting, f32 x, f32 y, f32 z) {
    s32 intensities[NUMLIGHTS_7];
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    s16 cellX;
    s16 cellY;
    s16 cellZ;
    s32 previousCount;
    s32 i;
    s32 j;
    s32 weakest;
    s32 weakestIntensity;
    s32 intensity;
    f32 distance;
    f32 attenuation;
    Lights7 *lights;
    LevelDataRootPrefixCandidate *root;
    LevelSpatialCellCandidate **cells;
    s32 countX;
    s32 countZ;
    LevelSpatialCellCandidate *cell;
    LevelPointLightPrefixCandidate **candidates;
    LevelPointLightPrefixCandidate *light;

    lights = &lighting->lightSets[g_nViewportMatrixBank];
    lights->l[0].l.col[0] = 0;
    lights->l[0].l.col[1] = 0;
    lights->l[0].l.col[2] = 0;
    lights->l[0].l.colc[0] = 0;
    lights->l[0].l.colc[1] = 0;
    lights->l[0].l.colc[2] = 0;
    root = g_pLevelRuntime->dataRoot;
    cellX = (s32)(x - root->spatialOrigin[0]) / root->spatialCellSize;
    cellY = (s32)(y - root->spatialOrigin[1]) / root->spatialCellSize;
    cellZ = (s32)(z - root->spatialOrigin[2]) / root->spatialCellSize;
    cells = root->spatialCells;
    countX = root->spatialCellsX;
    countZ = root->spatialCellsZ;
    if ((cellX >= countX || cellX < 0) || (cellZ >= countZ || cellZ < 0)) {
        return;
    }
    previousCount = lighting->lightCounts[g_nViewportMatrixBank];
    g_nSelectedPointLightCount = 0;
    if (*(cells + cellX + cellZ * countX)) {
        for (cell = *(cells + cellX + cellZ * countX); cell->payload.data; cell++) {
            if (!(cell->countAndFlags & LEVEL_CELL_POINT_LIGHTS) || cellY < cell->minimumY ||
                cellY > cell->maximumY) {
                continue;
            }
            candidates = cell->payload.pointLights;
            for (i = 0; i < (cell->countAndFlags & LEVEL_CELL_COUNT_MASK); i++, candidates++) {
                light = *candidates;
                directionX = x - light->position[0];
                directionY = y - light->position[1];
                directionZ = z - light->position[2];
                distance = sqrtf(directionX * directionX + directionY * directionY +
                                 directionZ * directionZ);
                if (!(distance < light->outerRadius)) {
                    continue;
                }
                if (distance < light->innerRadius || light->innerRadius == light->outerRadius) {
                    attenuation = 1.0f;
                } else {
                    attenuation =
                        (light->outerRadius - distance) / (light->outerRadius - light->innerRadius);
                }
                NormalizeVectorComponentsUnchecked(&directionX, &directionY, &directionZ);
                intensity = (light->color[0] + light->color[1] + light->color[2]) * attenuation;
                if (!intensity) {
                    continue;
                }
                if (g_nSelectedPointLightCount < NUMLIGHTS_7) {
                    lights->l[g_nSelectedPointLightCount].l.col[0] = light->color[0] * attenuation;
                    lights->l[g_nSelectedPointLightCount].l.colc[0] = light->color[0] * attenuation;
                    lights->l[g_nSelectedPointLightCount].l.col[1] = light->color[1] * attenuation;
                    lights->l[g_nSelectedPointLightCount].l.colc[1] = light->color[1] * attenuation;
                    lights->l[g_nSelectedPointLightCount].l.col[2] = light->color[2] * attenuation;
                    lights->l[g_nSelectedPointLightCount].l.colc[2] = light->color[2] * attenuation;
                    lights->l[g_nSelectedPointLightCount].l.dir[0] =
                        directionX * POINT_LIGHT_DIRECTION_SCALE;
                    lights->l[g_nSelectedPointLightCount].l.dir[1] =
                        directionY * POINT_LIGHT_DIRECTION_SCALE;
                    lights->l[g_nSelectedPointLightCount].l.dir[2] =
                        directionZ * POINT_LIGHT_DIRECTION_SCALE;
                    intensities[g_nSelectedPointLightCount] = intensity;
                    g_nSelectedPointLightCount++;
                } else {
                    weakestIntensity = intensities[0];
                    weakest = 0;
                    for (j = 0; j < NUMLIGHTS_7; j++) {
                        if (intensities[j] < weakestIntensity) {
                            weakestIntensity = intensities[j];
                            weakest = j;
                        }
                    }
                    if (intensity > weakestIntensity) {
                        lights->l[weakest].l.col[0] = light->color[0] * attenuation;
                        lights->l[weakest].l.colc[0] = light->color[0] * attenuation;
                        lights->l[weakest].l.col[1] = light->color[1] * attenuation;
                        lights->l[weakest].l.colc[1] = light->color[1] * attenuation;
                        lights->l[weakest].l.col[2] = light->color[2] * attenuation;
                        lights->l[weakest].l.colc[2] = light->color[2] * attenuation;
                        lights->l[weakest].l.dir[0] = directionX * POINT_LIGHT_DIRECTION_SCALE;
                        lights->l[weakest].l.dir[1] = directionY * POINT_LIGHT_DIRECTION_SCALE;
                        lights->l[weakest].l.dir[2] = directionZ * POINT_LIGHT_DIRECTION_SCALE;
                        intensities[weakest] = intensity;
                    }
                }
            }
        }
    }
    for (i = g_nSelectedPointLightCount; i < previousCount; i++) {
        lights->l[i].l.col[0] = 0;
        lights->l[i].l.col[1] = 0;
        lights->l[i].l.col[2] = 0;
        lights->l[i].l.colc[0] = 0;
        lights->l[i].l.colc[1] = 0;
        lights->l[i].l.colc[2] = 0;
    }
    lighting->lightCounts[g_nViewportMatrixBank] = g_nSelectedPointLightCount;
}
