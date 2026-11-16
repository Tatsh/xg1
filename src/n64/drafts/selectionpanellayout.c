#include "n64/drafts/selectionpanellayout.h"

#include "n64/drafts/vehicleselectionupdate.h"

void ArrangeVehicleSelectionPanels(s32 changedController, s32 snapToTargets) {
    s32 *layout;
    VehicleSelectionPanel *changed;
    s32 index;
    s32 coordinateIndex;
    s32 selected;
    s32 distanceLimit;
    f32 midpointScale;
    f32 horizontalDistance;
    f32 verticalDistance;

    switch (g_nVehicleSelectionPlayerCount) {
    case 0:
    default:
        return;
    case 1:
        layout = g_anVehicleSelectionSingleLayout;
        break;
    case 2:
        layout = g_anVehicleSelectionHorizontalLayout;
        if (g_nMultiplayerVerticalSplit) {
            layout = g_anVehicleSelectionVerticalLayout;
        }
        break;
    case 3:
        if (g_nThreePlayerWidePanel) {
            layout = g_anVehicleSelectionThreeHorizontalLayout;
            if (g_nMultiplayerVerticalSplit) {
                layout = g_anVehicleSelectionThreeVerticalLayout;
            }
        } else {
            layout = g_anVehicleSelectionThreeQuadrantsLayout;
        }
        break;
    case 4:
        layout = g_anVehicleSelectionFourLayout;
        break;
    }
    coordinateIndex = 0;
    for (index = 0; index < VEHICLE_SELECTION_PLAYER_COUNT; index++) {
        VehicleSelectionPanel *panel = &g_pVehicleSelectionPanels[index];

        if (panel->state) {
            panel->targetLeft = layout[coordinateIndex];
            panel->targetRight = layout[coordinateIndex + 1];
            panel->targetTop = layout[coordinateIndex + 2];
            panel->targetBottom = layout[coordinateIndex + 3];
            coordinateIndex += SELECTION_LAYOUT_COORDINATES;
        }
    }
    if (snapToTargets) {
        for (index = 0; index < VEHICLE_SELECTION_PLAYER_COUNT; index++) {
            VehicleSelectionPanel *panel = &g_pVehicleSelectionPanels[index];

            panel->leftVelocity = 0;
            panel->rightVelocity = 0;
            panel->topVelocity = 0;
            panel->bottomVelocity = 0;
            panel->left = panel->targetLeft;
            panel->right = panel->targetRight;
            panel->top = panel->targetTop;
            panel->bottom = panel->targetBottom;
        }
    } else if (changedController >= 0) {
        selected = changedController;
        distanceLimit = SELECTION_LAYOUT_DONOR_DISTANCE_LIMIT;
        midpointScale = g_flVehicleSelectionPanelMidpointScale;
        changed = &g_pVehicleSelectionPanels[changedController];
        for (index = 0; index < VEHICLE_SELECTION_PLAYER_COUNT; index++) {
            if (index != changedController && g_pVehicleSelectionPanels[index].state) {
                VehicleSelectionPanel *panel = &g_pVehicleSelectionPanels[index];

                horizontalDistance = (panel->left + panel->right) * midpointScale -
                                     (changed->targetLeft + changed->targetRight) * midpointScale;
                verticalDistance = (panel->top + panel->bottom) * midpointScale -
                                   (changed->targetTop + changed->targetBottom) * midpointScale;
                if ((s32)(__builtin_fabsf(horizontalDistance) + __builtin_fabsf(verticalDistance)) <
                    distanceLimit) {
                    selected = index;
                }
            }
        }
        changed->left = g_pVehicleSelectionPanels[selected].left;
        changed->right = g_pVehicleSelectionPanels[selected].right;
        changed->top = g_pVehicleSelectionPanels[selected].top;
        changed->bottom = g_pVehicleSelectionPanels[selected].bottom;
        changed->leftVelocity = g_pVehicleSelectionPanels[selected].leftVelocity;
        changed->rightVelocity = g_pVehicleSelectionPanels[selected].rightVelocity;
        changed->topVelocity = g_pVehicleSelectionPanels[selected].topVelocity;
        changed->bottomVelocity = g_pVehicleSelectionPanels[selected].bottomVelocity;
        changed->opacity = 0;
        if (g_pVehicleSelectionPanels[selected].opacity > SELECTION_LAYOUT_DONOR_OPACITY) {
            g_pVehicleSelectionPanels[selected].opacity = SELECTION_LAYOUT_DONOR_OPACITY;
        }
    }
}
