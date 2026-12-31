#include "n64/frontend/selectionpanellayout.h"

void ArrangeVehicleSelectionPanels(s32 changedController, s32 snapToTargets) {
    s32 *layout;
    VehicleSelectionPanel *changed;
    s32 index;
    s32 coordinateIndex;
    s32 selected;
    s32 distanceLimit;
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
        if (g_pVehicleSelectionPanels[index].state) {
            g_pVehicleSelectionPanels[index].targetLeft = layout[coordinateIndex];
            g_pVehicleSelectionPanels[index].targetRight = layout[coordinateIndex + 1];
            g_pVehicleSelectionPanels[index].targetTop = layout[coordinateIndex + 2];
            g_pVehicleSelectionPanels[index].targetBottom = layout[coordinateIndex + 3];
            coordinateIndex += SELECTION_LAYOUT_COORDINATES;
        }
    }
    if (snapToTargets) {
        for (index = 0; index < VEHICLE_SELECTION_PLAYER_COUNT; index++) {
            g_pVehicleSelectionPanels[index].leftVelocity = 0;
            g_pVehicleSelectionPanels[index].rightVelocity = 0;
            g_pVehicleSelectionPanels[index].topVelocity = 0;
            g_pVehicleSelectionPanels[index].bottomVelocity = 0;
            g_pVehicleSelectionPanels[index].left = g_pVehicleSelectionPanels[index].targetLeft;
            g_pVehicleSelectionPanels[index].right = g_pVehicleSelectionPanels[index].targetRight;
            g_pVehicleSelectionPanels[index].top = g_pVehicleSelectionPanels[index].targetTop;
            g_pVehicleSelectionPanels[index].bottom = g_pVehicleSelectionPanels[index].targetBottom;
        }
    } else if (changedController >= 0) {
        distanceLimit = SELECTION_LAYOUT_DONOR_DISTANCE_LIMIT;
        changed = &g_pVehicleSelectionPanels[changedController];
        selected = changedController;
        for (index = 0; index < VEHICLE_SELECTION_PLAYER_COUNT; index++) {
            if (index != changedController && g_pVehicleSelectionPanels[index].state) {
                VehicleSelectionPanel *panel = &g_pVehicleSelectionPanels[index];

                horizontalDistance = (panel->left + panel->right) * 0.5f -
                                     (changed->targetLeft + changed->targetRight) * 0.5f;
                verticalDistance = (panel->top + panel->bottom) * 0.5f -
                                   (changed->targetTop + changed->targetBottom) * 0.5f;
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
