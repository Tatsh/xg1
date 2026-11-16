#include "selectionpanel.h"

#include "n64/gamesavestate.h"

s32 UpdateVehicleSelectionPanel(VehicleSelectionPanel *panel,
                                MenuControllerInput *input,
                                s32 active) {
    s32 button;
    s32 row;
    s32 i;
    u32 pressedButtons;
    u32 *bindings;
    u32 *selectedBinding;
    f32 angle;
    f32 amount;

    if (active && panel->state == SELECT_PANEL_READY) {
        if (panel->readyOpacity < SELECTION_OPACITY_MAX) {
            panel->readyOpacity += SELECTION_READY_FADE_STEP;
        }
    } else if (panel->readyOpacity > 0) {
        panel->readyOpacity -= SELECTION_READY_FADE_STEP;
    }
    if (active) {
        if (panel->state == SELECT_PANEL_BROWSING) {
            if (panel->controlsOpen) {
                if (input[g_nFrontendActiveControllerPort].pressedButtons & CONT_START) {
                    goto closeControls;
                }
                if (input[g_nFrontendActiveControllerPort].repeatedButtons & MENU_STICK_UP) {
                    if (panel->controlsRow > SELECT_CONTROL_NAME) {
                        QueueSoundEffectWithControls(SELECTION_ROW_SOUND,
                                                     1.0f,
                                                     SELECTION_MENU_SOUND_VOLUME,
                                                     SELECT_SOUND_PAN(panel),
                                                     0);
                        panel->controlsRow--;
                    }
                } else if (input[g_nFrontendActiveControllerPort].repeatedButtons &
                           MENU_STICK_DOWN) {
                    if (panel->controlsRow < SELECT_CONTROL_CLOSE) {
                        QueueSoundEffectWithControls(SELECTION_ROW_SOUND,
                                                     1.0f,
                                                     SELECTION_MENU_SOUND_VOLUME,
                                                     SELECT_SOUND_PAN(panel),
                                                     0);
                        panel->controlsRow++;
                    }
                } else {
                    switch (panel->controlsRow) {
                    case SELECT_CONTROL_NAME:
                        if (input[g_nFrontendActiveControllerPort].pressedButtons & CONT_A) {
                            QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                         1.0f,
                                                         SELECTION_MENU_SOUND_VOLUME,
                                                         SELECT_SOUND_PAN(panel),
                                                         0);
                            active = 0;
                            OpenResultRecordNameEntry(panel->profile, 0, 0, 0);
                        } else if (input[g_nFrontendActiveControllerPort].pressedButtons &
                                   (CONT_B | CONT_G | CONT_R)) {
                            goto closeControls;
                        }
                        break;
                    case SELECT_CONTROL_SPEED:
                    case SELECT_CONTROL_FORCED_MOVEMENT:
                    case SELECT_CONTROL_SECONDARY:
                    case SELECT_CONTROL_BOOST:
                    case SELECT_CONTROL_PRIMARY_FIRE:
                    case SELECT_CONTROL_WEAPON_FIRE:
                    case SELECT_CONTROL_CAMERA:
                    case SELECT_CONTROL_LABELS:
                        row = panel->controlsRow;
                        button = 1;
                        bindings = panel->profile->bindings.buttons;
                        pressedButtons = input[g_nFrontendActiveControllerPort].pressedButtons;
                        while (!(pressedButtons & button)) {
                            button <<= 1;
                            if (button > SELECTION_PHYSICAL_BUTTON_MASK) {
                                break;
                            }
                        }
                        if (button <= SELECTION_PHYSICAL_BUTTON_MASK) {
                            QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                         1.0f,
                                                         SELECTION_MENU_SOUND_VOLUME,
                                                         SELECT_SOUND_PAN(panel),
                                                         0);
                            switch (row) {
                            case SELECT_CONTROL_SPEED:
                                selectedBinding = &bindings[0];
                                break;
                            case SELECT_CONTROL_FORCED_MOVEMENT:
                                selectedBinding = &bindings[3];
                                break;
                            case SELECT_CONTROL_SECONDARY:
                                selectedBinding = &bindings[1];
                                break;
                            case SELECT_CONTROL_BOOST:
                                selectedBinding = &bindings[4];
                                break;
                            case SELECT_CONTROL_PRIMARY_FIRE:
                                selectedBinding = &bindings[5];
                                break;
                            case SELECT_CONTROL_WEAPON_FIRE:
                                selectedBinding = &bindings[6];
                                break;
                            case SELECT_CONTROL_CAMERA:
                                selectedBinding = &bindings[2];
                                break;
                            case SELECT_CONTROL_LABELS:
                                selectedBinding = &bindings[7];
                                break;
                            default:
                                goto updateAnimations;
                            }
                            for (i = 0; i < SELECTION_ASSIGNABLE_CONTROLS; i++) {
                                if (bindings[i] == (u32)button) {
                                    bindings[i] = *selectedBinding;
                                    break;
                                }
                            }
                            *selectedBinding = button;
                        }
                        break;
                    case SELECT_CONTROL_RESET:
                        if (input[g_nFrontendActiveControllerPort].pressedButtons & CONT_A) {
                            QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                         1.0f,
                                                         SELECTION_MENU_SOUND_VOLUME,
                                                         SELECT_SOUND_PAN(panel),
                                                         0);
                            panel->profile->bindings.actions = g_sPlayerControlResetMapping;
                        } else if (input[g_nFrontendActiveControllerPort].pressedButtons &
                                   (CONT_B | CONT_G | CONT_R)) {
                            goto closeControls;
                        }
                        break;
                    case SELECT_CONTROL_CLOSE:
                        if (input[g_nFrontendActiveControllerPort].pressedButtons &
                            (CONT_A | CONT_B | CONT_G | CONT_R)) {
                        closeControls:
                            QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                         1.0f,
                                                         SELECTION_MENU_SOUND_VOLUME,
                                                         SELECT_SOUND_PAN(panel),
                                                         0);
                            panel->controlsOpen = 0;
                        }
                        break;
                    }
                }
            } else if (input[g_nFrontendActiveControllerPort].pressedButtons & (CONT_B | CONT_G)) {
                if (g_nVehicleSelectionPlayerCount > g_nVehicleSelectionMinimumPlayers ||
                    g_nVehicleSelectionExitAllowed) {
                    QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                 1.0f,
                                                 SELECTION_MENU_SOUND_VOLUME,
                                                 SELECT_SOUND_PAN(panel),
                                                 0);
                    if (g_nVehicleSelectionPlayerCount >
                            SELECT_MAX(g_nVehicleSelectionMinimumPlayers, 1) &&
                        ((g_sPhysicsRaceConfiguration.mode != SELECTION_FIRST_PROGRESSION_SERIES &&
                          g_sPhysicsRaceConfiguration.mode != SELECTION_SECOND_PROGRESSION_SERIES &&
                          g_sPhysicsRaceConfiguration.mode != SELECTION_THIRD_PROGRESSION_SERIES) ||
                         panel->controllerIndex > 0)) {
                        panel->state = SELECT_PANEL_HIDDEN;
                        g_nVehicleSelectionPlayerCount--;
                        ArrangeVehicleSelectionPanels(-1, 0);
                    } else {
                        g_nVehicleSelectionExitRequested = 1;
                    }
                }
            } else if (input[g_nFrontendActiveControllerPort].pressedButtons &
                       (CONT_A | CONT_START)) {
                QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                             1.0f,
                                             SELECTION_MENU_SOUND_VOLUME,
                                             SELECT_SOUND_PAN(panel),
                                             0);
                panel->state = SELECT_PANEL_READY;
            } else if (input[g_nFrontendActiveControllerPort].repeatedButtons &
                       (MENU_STICK_RIGHT | MENU_STICK_UP | CONT_UP | CONT_RIGHT)) {
                QueueSoundEffectWithControls(
                    SELECTION_VEHICLE_SOUND,
                    1.0f,
                    SELECTION_BROWSE_SOUND_BASE +
                        (panel->previewOpacity << SELECTION_BROWSE_SOUND_SHIFT),
                    SELECT_SOUND_PAN(panel),
                    0);
                panel->profile->identity.vehicleIndex++;
                if (panel->profile->identity.vehicleIndex >= g_nVehicleSelectionAvailableVehicles) {
                    panel->profile->identity.vehicleIndex = 0;
                }
            } else if (input[g_nFrontendActiveControllerPort].repeatedButtons &
                       (MENU_STICK_LEFT | MENU_STICK_DOWN | CONT_DOWN | CONT_LEFT)) {
                QueueSoundEffectWithControls(
                    SELECTION_VEHICLE_SOUND,
                    1.0f,
                    SELECTION_BROWSE_SOUND_BASE +
                        (panel->previewOpacity << SELECTION_BROWSE_SOUND_SHIFT),
                    SELECT_SOUND_PAN(panel),
                    0);
                panel->profile->identity.vehicleIndex--;
                if (panel->profile->identity.vehicleIndex < 0) {
                    panel->profile->identity.vehicleIndex =
                        g_nVehicleSelectionAvailableVehicles - 1;
                }
            } else if (input[g_nFrontendActiveControllerPort].pressedButtons & CONT_L) {
                if (g_nVehicleSelectionPlayerCount == 2) {
                    QueueSoundEffectWithControls(SELECTION_LAYOUT_SOUND,
                                                 1.0f,
                                                 SELECTION_OPTION_SOUND_VOLUME,
                                                 SELECT_SOUND_PAN(panel),
                                                 0);
                    g_sLiveGameSave.multiplayerVerticalSplit =
                        !g_sLiveGameSave.multiplayerVerticalSplit;
                } else if (g_nVehicleSelectionPlayerCount == 3) {
                    QueueSoundEffectWithControls(SELECTION_LAYOUT_SOUND,
                                                 1.0f,
                                                 SELECTION_OPTION_SOUND_VOLUME,
                                                 SELECT_SOUND_PAN(panel),
                                                 0);
                    if (!g_sLiveGameSave.threePlayerWidePanel) {
                        g_sLiveGameSave.threePlayerWidePanel = 1;
                        g_sLiveGameSave.multiplayerVerticalSplit = 1;
                    } else if (g_sLiveGameSave.multiplayerVerticalSplit) {
                        g_sLiveGameSave.multiplayerVerticalSplit = 0;
                    } else {
                        g_sLiveGameSave.threePlayerWidePanel = 0;
                    }
                }
                ArrangeVehicleSelectionPanels(-1, 0);
            } else if (input[g_nFrontendActiveControllerPort].pressedButtons & CONT_R) {
                QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                             1.0f,
                                             SELECTION_OPTION_SOUND_VOLUME,
                                             SELECT_SOUND_PAN(panel),
                                             0);
                panel->controlsOpen = 1;
            }
        } else if (panel->state == SELECT_PANEL_READY) {
            if (input[g_nFrontendActiveControllerPort].pressedButtons & (CONT_B | CONT_G)) {
                QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                             1.0f,
                                             SELECTION_MENU_SOUND_VOLUME,
                                             SELECT_SOUND_PAN(panel),
                                             0);
                panel->state = SELECT_PANEL_BROWSING;
            }
        }
    }
updateAnimations:
    if (panel->controlsOpen) {
        panel->controlsOpacity += SELECT_MIN(SELECTION_OPACITY_MAX - panel->controlsOpacity,
                                             SELECTION_CONTROLS_FADE_STEP);
    } else {
        panel->controlsOpacity -= SELECT_MIN(panel->controlsOpacity, SELECTION_CONTROLS_FADE_STEP);
    }
    if (panel->state == SELECT_PANEL_BROWSING && !panel->controlsOpen) {
        if (panel->displayedVehicle != panel->profile->identity.vehicleIndex) {
            if (panel->previewOpacity > SELECTION_VEHICLE_FADE_STEP) {
                panel->previewOpacity -= SELECTION_VEHICLE_FADE_STEP;
            } else {
                panel->displayedVehicle = panel->profile->identity.vehicleIndex;
            }
        } else if (panel->previewOpacity < SELECTION_OPACITY_MAX) {
            panel->previewOpacity += SELECT_MIN(SELECTION_OPACITY_MAX - panel->previewOpacity,
                                                SELECTION_VEHICLE_FADE_STEP);
        }
        if (panel->displayedVehicle >= 0) {
            if (panel->statisticsOpacity < SELECTION_OPACITY_MAX) {
                panel->statisticsOpacity += SELECT_MIN(
                    SELECTION_OPACITY_MAX - panel->statisticsOpacity, SELECTION_VEHICLE_FADE_STEP);
            }
            for (i = 0; i < SELECTION_STATISTIC_COUNT; i++) {
                if (panel->statistics[i] <
                    (g_aanVehicleSelectionStatistics[panel->profile->identity.vehicleIndex][i]
                     << SELECTION_STATISTIC_FRACTION)) {
                    panel->statistics[i] += SELECTION_STATISTIC_STEP;
                    break;
                } else if (panel->statistics[i] >
                           (g_aanVehicleSelectionStatistics[panel->profile->identity.vehicleIndex]
                                                           [i]
                            << SELECTION_STATISTIC_FRACTION)) {
                    panel->statistics[i] -= SELECTION_STATISTIC_STEP;
                    break;
                }
            }
        } else {
            panel->statisticsOpacity -=
                SELECT_MIN(panel->statisticsOpacity, SELECTION_STATS_FADE_STEP);
        }
    } else if (!panel->controlsOpen) {
        panel->displayedVehicle = panel->profile->identity.vehicleIndex;
        if (panel->previewOpacity > SELECTION_READY_PREVIEW_OPACITY) {
            panel->previewOpacity -= SELECTION_READY_PREVIEW_FADE_STEP;
        }
        if (panel->previewOpacity < SELECTION_READY_PREVIEW_OPACITY) {
            panel->previewOpacity += SELECTION_READY_PREVIEW_FADE_STEP;
        }
        panel->statisticsOpacity -= SELECT_MIN(panel->statisticsOpacity, SELECTION_STATS_FADE_STEP);
    } else {
        if (panel->previewOpacity > SELECTION_CONTROLS_PREVIEW_OPACITY) {
            panel->previewOpacity -= SELECTION_CONTROLS_PREVIEW_FADE_STEP;
        }
        if (panel->statisticsOpacity > SELECTION_CONTROLS_STATS_OPACITY) {
            panel->statisticsOpacity -= SELECTION_CONTROLS_STATS_FADE_STEP;
        }
    }
    panel->roll += panel->rollVelocity;
    if (panel->roll < 0.0f) {
        panel->roll += SELECTION_FULL_TURN;
    } else if (panel->roll >= SELECTION_FULL_TURN) {
        panel->roll -= SELECTION_FULL_TURN;
    }
    panel->pitch += panel->pitchVelocity;
    if (panel->pitch < 0.0f) {
        panel->pitch += SELECTION_FULL_TURN;
    } else if (panel->pitch >= SELECTION_FULL_TURN) {
        panel->pitch -= SELECTION_FULL_TURN;
    }
    panel->yaw += panel->yawVelocity;
    if (panel->yaw < 0.0f) {
        panel->yaw += SELECTION_FULL_TURN;
    } else if (panel->yaw >= SELECTION_FULL_TURN) {
        panel->yaw -= SELECTION_FULL_TURN;
    }
    if (active) {
        if (input[g_nFrontendActiveControllerPort].heldButtons & CONT_C) {
            panel->pitchVelocity -= SELECTION_ROTATION_INPUT_STEP;
        }
        if (input[g_nFrontendActiveControllerPort].heldButtons & CONT_F) {
            panel->pitchVelocity += SELECTION_ROTATION_INPUT_STEP;
        }
    }
    panel->pitchVelocity =
        (panel->pitchVelocity * SELECTION_PITCH_INERTIA + 1.0f) * (SELECTION_PITCH_DAMPING);
    if (active) {
        if (input[g_nFrontendActiveControllerPort].heldButtons & CONT_E) {
            panel->yawVelocity -= SELECTION_ROTATION_INPUT_STEP;
        }
        if (input[g_nFrontendActiveControllerPort].heldButtons & CONT_D) {
            panel->yawVelocity += SELECTION_ROTATION_INPUT_STEP;
        }
    }
    panel->yawVelocity *= SELECTION_YAW_DAMPING;
    angle = panel->yaw;
    if (angle > SELECTION_HALF_TURN) {
        angle -= SELECTION_FULL_TURN;
    }
    if (angle < -SELECTION_HALF_TURN) {
        angle += SELECTION_FULL_TURN;
    }
    amount = SELECT_ABS(angle);
    if (angle > 0.0f) {
        amount *= SELECTION_YAW_CENTERING;
        panel->yawVelocity -= amount;
        panel->yaw -= amount;
    } else {
        amount *= SELECTION_YAW_CENTERING;
        panel->yawVelocity += amount;
        panel->yaw += amount;
    }
    if (SELECT_ABS(angle) < SELECTION_ROTATION_INPUT_STEP &&
        SELECT_ABS(panel->yawVelocity) < SELECTION_YAW_REST_SPEED) {
        panel->yawVelocity = 0;
        panel->yaw = 0;
    }
    panel->previewTicks++;
    if (SELECT_ABS(panel->left - panel->targetLeft) > 1.0f) {
        panel->left += panel->leftVelocity;
        panel->leftVelocity =
            (panel->leftVelocity + (panel->targetLeft - panel->left) * (SELECTION_PANEL_SPRING)) *
            SELECTION_PANEL_DAMPING;
    } else {
        panel->left = panel->targetLeft;
    }
    if (SELECT_ABS(panel->right - panel->targetRight) > 1.0f) {
        panel->right += panel->rightVelocity;
        panel->rightVelocity = (panel->rightVelocity +
                                (panel->targetRight - panel->right) * (SELECTION_PANEL_SPRING)) *
                               SELECTION_PANEL_DAMPING;
    } else {
        panel->right = panel->targetRight;
    }
    if (SELECT_ABS(panel->top - panel->targetTop) > 1.0f) {
        panel->top += panel->topVelocity;
        panel->topVelocity =
            (panel->topVelocity + (panel->targetTop - panel->top) * (SELECTION_PANEL_SPRING)) *
            SELECTION_PANEL_DAMPING;
    } else {
        panel->top = panel->targetTop;
    }
    if (SELECT_ABS(panel->bottom - panel->targetBottom) > 1.0f) {
        panel->bottom += panel->bottomVelocity;
        panel->bottomVelocity = (panel->bottomVelocity +
                                 (panel->targetBottom - panel->bottom) * (SELECTION_PANEL_SPRING)) *
                                SELECTION_PANEL_DAMPING;
    } else {
        panel->bottom = panel->targetBottom;
    }
    if (panel->opacity < SELECTION_OPACITY_MAX) {
        panel->opacity += SELECTION_PANEL_FADE_STEP;
        if (panel->opacity > SELECTION_OPACITY_MAX) {
            panel->opacity = SELECTION_OPACITY_MAX;
        }
    }
    return active;
}
