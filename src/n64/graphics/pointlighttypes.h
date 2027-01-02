#ifndef XG1_N64_POINTLIGHT_TYPES_H
#define XG1_N64_POINTLIGHT_TYPES_H

/**
 * @file
 * Layouts of level point lights and of the entries of the level spatial cell grid.
 */

#include "ultratypes.h"

/**
 * Recovered prefix of a level point light. Field recovery ends at the colour; the source allocation
 * and stride remain unverified.
 */
typedef struct {
    s32 position[3]; /*!< World position, at 0x0. */
    s16 outerRadius; /*!< Distance at and beyond which the light is ignored, at 0xC. */
    s16 innerRadius; /*!< Distance within which the light has full strength, at 0xE. */
    u8 color[3];     /*!< Red, green, and blue at full strength, at 0x10. */
} LevelPointLightPrefixCandidate;

/** Payload pointer of a spatial cell entry, interpreted by LEVEL_CELL_POINT_LIGHTS. */
typedef union {
    void *data; /*!< Untyped payload; a collision entry points to a 16-bit triangle list. */
    LevelPointLightPrefixCandidate **pointLights; /*!< Point lights of a light entry. */
} LevelSpatialCellPayload;

/**
 * One entry in the list of a level spatial grid column. A column list ends at an entry with a null
 * payload.
 */
typedef struct {
    LevelSpatialCellPayload payload; /*!< Collision triangles or point lights, at 0x0. */
    s16 countAndFlags; /*!< Entry count in the low 15 bits and the point-light flag, at 0x4. */
    u8 maximumY;       /*!< Highest grid layer the point lights apply to, at 0x6. */
    u8 minimumY;       /*!< Lowest grid layer of the entry, at 0x7. */
} LevelSpatialCellCandidate;

/** Fields of LevelSpatialCellCandidate.countAndFlags. */
enum {
    LEVEL_CELL_POINT_LIGHTS = 0x8000, /*!< The payload is an array of point-light pointers. */
    LEVEL_CELL_COUNT_MASK = 0x7fff    /*!< Number of triangles or point lights in the payload. */
};

#endif
