#ifndef XG1_VEHICLESELECTION_H
#define XG1_VEHICLESELECTION_H

#include "gbi.h"

typedef struct VehicleSelectionPanel VehicleSelectionPanel;
typedef struct SelectionProfilePrefixCandidate SelectionProfilePrefixCandidate;

struct VehicleSelectionPanel {
    s32 controllerIndex;
    s32 state;
    SelectionProfilePrefixCandidate *profile;
    s32 opacity;
    f32 left, right, top, bottom;
    f32 targetLeft, targetRight, targetTop, targetBottom;
    f32 leftVelocity, rightVelocity, topVelocity, bottomVelocity;
    s32 readyOpacity;
    s32 displayedVehicle;
    s32 previewOpacity;
    s32 statisticsOpacity;
    s32 statistics[5];
    f32 roll, pitch, yaw;
    f32 rollVelocity, pitchVelocity, yawVelocity;
    s32 previewTicks;
    Vp viewports[2];
    Lights7 lights[2];
    s32 controlsOpen;
    s32 controlsOpacity;
    s32 controlsRow;
};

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
