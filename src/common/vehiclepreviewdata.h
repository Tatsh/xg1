#ifndef XG1_VEHICLEPREVIEWDATA_H
#define XG1_VEHICLEPREVIEWDATA_H

#include "gbi.h"

/** @ghidraAddress USA: 0x8009e4a8 */
extern const f64 g_dVehiclePreviewLightRedPhaseStep;
/** @ghidraAddress USA: 0x8009e4b0 */
extern const f64 g_dVehiclePreviewLightColorRange;
/** @ghidraAddress USA: 0x8009e4b8 */
extern const f64 g_dVehiclePreviewLightGreenPhaseStep;
/** @ghidraAddress USA: 0x8009e4c0 */
extern const f64 g_dVehiclePreviewLightBluePhaseStep;
/** @ghidraAddress USA: 0x8009e4c8 */
extern const f64 g_dVehiclePreviewMaterialRedPhaseStep;
/** @ghidraAddress USA: 0x8009e4d0 */
extern const f64 g_dVehiclePreviewMaterialColorRange;
/** @ghidraAddress USA: 0x8009e4d8 */
extern const f64 g_dVehiclePreviewMaterialGreenPhaseStep;
/** @ghidraAddress USA: 0x8009e4e0 */
extern const f64 g_dVehiclePreviewMaterialColorCenter;
/** @ghidraAddress USA: 0x8009e4e8 */
extern const f64 g_dVehiclePreviewMaterialBluePhaseStep;

/** @ghidraAddress USA: 0x8010d088 */
extern Vtx g_adVehiclePreviewScanVertices[8];

/** @ghidraAddress USA: 0x8010d108 */
extern Gfx g_adVehiclePreviewScanPlanes[4];

/** @ghidraAddress USA: 0x8010d128 */
extern Vtx g_adVehiclePreviewTexturedScanVertices[4];

/** @ghidraAddress USA: 0x8010d168 */
extern Gfx g_adVehiclePreviewTexturedScanPlane[3];

#endif
