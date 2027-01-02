#ifndef XG1_VEHICLEPREVIEWDATA_H
#define XG1_VEHICLEPREVIEWDATA_H

/**
 * @file
 * Vertices and display lists of the scan planes drawn over the vehicle selection preview.
 */

#include "gbi.h"

/**
 * Corners of two 200-unit squares, an opaque white one at depth 16 and a translucent yellow one
 * at depth -32.
 *
 * @ghidraAddress USA: 0x8010d088
 */
extern Vtx g_adVehiclePreviewScanVertices[8];

/**
 * Display list that loads the eight scan vertices and draws both squares.
 *
 * @ghidraAddress USA: 0x8010d108
 */
extern Gfx g_adVehiclePreviewScanPlanes[4];

/**
 * Corners of a white 200-unit square at depth 16, with texture coordinates over 32 texels.
 *
 * @ghidraAddress USA: 0x8010d128
 */
extern Vtx g_adVehiclePreviewTexturedScanVertices[4];

/**
 * Display list that loads the four textured vertices and draws the textured square.
 *
 * @ghidraAddress USA: 0x8010d168
 */
extern Gfx g_adVehiclePreviewTexturedScanPlane[3];

#endif
