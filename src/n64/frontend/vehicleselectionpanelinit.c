#include "common/random.h"
#include "n64/frontend/selectionpanel.h"
#include "n64/frontend/vehicleselectioninit.h"

enum {
    VEHICLE_PANEL_CENTER_X = 160,
    VEHICLE_PANEL_CENTER_Y = 120,
    VEHICLE_PANEL_NO_DISPLAYED_VEHICLE = -1,
    VEHICLE_PANEL_ROTATION_DEGREES = 360,
    VEHICLE_PANEL_PREVIEW_PHASE_TICKS = 1000
};

void InitializeVehicleSelectionPanel(VehicleSelectionPanel *panel,
                                     SelectionProfilePrefixCandidate *profile,
                                     s32 controller) {
    panel->controllerIndex = controller;
    panel->state = SELECT_PANEL_HIDDEN;
    panel->profile = profile;
    panel->opacity = 0;
    panel->readyOpacity = 0;
    panel->displayedVehicle = VEHICLE_PANEL_NO_DISPLAYED_VEHICLE;
    panel->previewOpacity = 0;
    panel->statisticsOpacity = 0;
    panel->leftVelocity = panel->rightVelocity = panel->topVelocity = panel->bottomVelocity = 0.0f;
    panel->roll = 0.0f;
    panel->left = panel->right = panel->targetLeft = panel->targetRight = VEHICLE_PANEL_CENTER_X;
    panel->top = panel->bottom = panel->targetTop = panel->targetBottom = VEHICLE_PANEL_CENTER_Y;
    panel->pitch = (f32)(NextMixed64RandomValue() % VEHICLE_PANEL_ROTATION_DEGREES);
    panel->yaw = 0.0f;
    panel->rollVelocity = 0.0f;
    panel->pitchVelocity = 0.0f;
    panel->yawVelocity = 0.0f;
    panel->previewTicks = NextMixed64RandomValue() % VEHICLE_PANEL_PREVIEW_PHASE_TICKS;
    panel->controlsOpen = 0;
    panel->controlsOpacity = 0;
    panel->controlsRow = SELECT_CONTROL_CLOSE;
}
