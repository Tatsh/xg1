#ifndef XG1_N64_POINTLIGHTS_H
#define XG1_N64_POINTLIGHTS_H

/**
 * @file
 * State and constants of the selection of the strongest level point lights near a position.
 */

#include "common/vector.h"
#include "math.h"
#include "n64/graphics/lighting.h"
#include "n64/resource/levelresources.h"

/**
 * Factor applied to a normalised light direction before it is stored in the signed 8-bit
 * direction of a libultra light.
 */
#define POINT_LIGHT_DIRECTION_SCALE 128.0f

/**
 * Number of point lights SelectStrongestLocalPointLights wrote for the current position, from 0
 * to seven. The routine resets the count to zero before it scans the spatial cell.
 *
 * @ghidraAddress USA: 0x80106dd4
 */
extern s32 g_nSelectedPointLightCount;

#endif
