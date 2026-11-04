#ifndef XG1_VEHICLESELECTION_H
#define XG1_VEHICLESELECTION_H

#include "ultratypes.h"

typedef struct VehicleSelectionPanel VehicleSelectionPanel;

#define VEHICLE_SELECTION_PLAYER_COUNT 4

/** @ghidraAddress USA: 0x8017aa20 */
extern VehicleSelectionPanel
    *g_apVehicleSelectionPreviewSoundPanels[VEHICLE_SELECTION_PLAYER_COUNT];

/** @ghidraAddress USA: 0x8017aa10 */
extern u16 g_wVehicleSelectionPanelsHandle;

/** @ghidraAddress USA: 0x8017aa78 */
extern u16 g_wVehicleSelectionTextureHandle;

/** @ghidraAddress USA: 0x8017aa7a */
extern u16 g_wVehicleSelectionStatsSpriteHandle;

/** @ghidraAddress USA: 0x800e743c */
void ReleaseVehicleSelectionScreen(void);

#endif
