#ifndef XG1_N64_POINTLIGHT_TYPES_H
#define XG1_N64_POINTLIGHT_TYPES_H

#include "ultratypes.h"

/* Field recovery ends at colour; the source allocation and stride remain unverified. */
typedef struct {
    s32 position[3];
    s16 outerRadius;
    s16 innerRadius;
    u8 color[3];
} LevelPointLightPrefixCandidate;

typedef union {
    void *data;
    LevelPointLightPrefixCandidate **pointLights;
} LevelSpatialCellPayload;

typedef struct {
    LevelSpatialCellPayload payload;
    s16 countAndFlags;
    u8 maximumY;
    u8 minimumY;
} LevelSpatialCellCandidate;

enum { LEVEL_CELL_POINT_LIGHTS = 0x8000, LEVEL_CELL_COUNT_MASK = 0x7fff };

#endif
