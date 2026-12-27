#include "selectionpanel.h"

#include "n64/drafts/vehiclepreview.h"
#include "n64/drafts/vehicleselectioninit.h"
#include "n64/gamesavestate.h"

#define PREVIEW_SOUND_MIN(first, second) ((first) <= (second) ? (first) : (second))

enum {
    PREVIEW_SOUND_CENTER_PAN = 64,
    PREVIEW_SOUND_PRIORITY = 127,
    PREVIEW_SOUND_VOLUME_STEP = 2048,
    PREVIEW_SOUND_LONG_PERIOD = 150,
    PREVIEW_SOUND_LONG_PEAK = 75,
    PREVIEW_SOUND_LONG_GAIN = 437,
    PREVIEW_SOUND_SHORT_PERIOD = 110,
    PREVIEW_SOUND_SHORT_PEAK = 37,
    PREVIEW_SOUND_SHORT_REFLECTION = 74,
    PREVIEW_SOUND_SHORT_GAIN = 443,
    PREVIEW_SOUND_SHORT_MULTIPLIER = 2,
    PREVIEW_SOUND_OPACITY_DIVISOR = 320
};

#define PREVIEW_SOUND_INITIAL_PITCH 1.0f
#define PREVIEW_SOUND_PAN_SCALE (127.0f / 640.0f)
#define PREVIEW_SOUND_PAN_MAXIMUM 127.0f

s32 HandleVehicleSelectionPreviewSound(s32 event,
                                       SoundEffectSlot *slot,
                                       u32 userData1,
                                       u32 userData2) {
    VehicleSelectionPanel *panel = g_apVehicleSelectionPreviewSoundPanels[userData2];
    s32 volume;
    s32 phase;
    s32 longPulse;
    s32 shortPulse;
    s32 *currentVolume;

    switch (event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->pan = PREVIEW_SOUND_CENTER_PAN;
        slot->volumeFixed16 = 0;
        slot->effectsMix = 0;
        slot->priority = PREVIEW_SOUND_PRIORITY;
        slot->pitchMultiplier = PREVIEW_SOUND_INITIAL_PITCH;
        break;
    case SOUND_EFFECT_CALLBACK_UPDATE:
        if (panel) {
            slot->pan =
                PREVIEW_SOUND_MIN((panel->left + panel->right) * PREVIEW_SOUND_PAN_SCALE,
                                  PREVIEW_SOUND_PAN_MAXIMUM) <= 0.0f ?
                    0 :
                    (s32)PREVIEW_SOUND_MIN((panel->left + panel->right) * PREVIEW_SOUND_PAN_SCALE,
                                           PREVIEW_SOUND_PAN_MAXIMUM);
            volume = 0;
            if (panel->state != SELECT_PANEL_READY && !panel->controlsOpen) {
                phase = panel->previewTicks;
                phase %= PREVIEW_SOUND_LONG_PERIOD;
                if (phase - PREVIEW_SOUND_LONG_PEAK >= 0) {
                    longPulse = (PREVIEW_SOUND_LONG_PERIOD - phase) * PREVIEW_SOUND_LONG_GAIN;
                } else {
                    longPulse = phase * PREVIEW_SOUND_LONG_GAIN;
                }
                phase = panel->previewTicks;
                phase %= PREVIEW_SOUND_SHORT_PERIOD;
                if (phase - PREVIEW_SOUND_SHORT_PEAK >= 0) {
                    shortPulse = (PREVIEW_SOUND_SHORT_REFLECTION - phase) *
                                 PREVIEW_SOUND_SHORT_GAIN * PREVIEW_SOUND_SHORT_MULTIPLIER;
                } else {
                    shortPulse = phase * PREVIEW_SOUND_SHORT_GAIN * PREVIEW_SOUND_SHORT_MULTIPLIER;
                }
                volume = longPulse;
                if (volume < shortPulse) {
                    volume = shortPulse;
                }
                volume = volume * panel->previewOpacity / PREVIEW_SOUND_OPACITY_DIVISOR;
            }
            currentVolume = &slot->volumeFixed16;
            if (*currentVolume < volume) {
                *currentVolume = (volume - *currentVolume) < PREVIEW_SOUND_VOLUME_STEP ?
                                     *currentVolume + (volume - *currentVolume) :
                                     *currentVolume + PREVIEW_SOUND_VOLUME_STEP;
            } else {
                *currentVolume = (*currentVolume - volume) < PREVIEW_SOUND_VOLUME_STEP ?
                                     *currentVolume - (*currentVolume - volume) :
                                     *currentVolume - PREVIEW_SOUND_VOLUME_STEP;
            }
        } else {
            slot->volumeFixed16 = slot->volumeFixed16 < PREVIEW_SOUND_VOLUME_STEP ?
                                      0 :
                                      slot->volumeFixed16 - PREVIEW_SOUND_VOLUME_STEP;
            if (slot->volumeFixed16 <= 0) {
                return -1;
            }
        }
        break;
    }
    return 0;
}

s32 UpdateVehicleSelectionPanel(VehicleSelectionPanel *panel,
                                MenuControllerInput *input,
                                s32 active) {
    MenuControllerInput *current;
    s32 button;
    s32 row;
    s32 i;
    u32 pressedButtons;
    u32 *bindings;
    u32 *selectedBinding;
    f32 angle;
    f32 amount;
    f32 speed;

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
                current = &input[g_nFrontendActiveControllerPort];
                if (current->pressedButtons & CONT_START) {
                    goto closeControls;
                }
                if (current->repeatedButtons & MENU_STICK_UP) {
                    if (panel->controlsRow > SELECT_CONTROL_NAME) {
                        QueueSoundEffectWithControls(SELECTION_ROW_SOUND,
                                                     1.0f,
                                                     SELECTION_MENU_SOUND_VOLUME,
                                                     SELECT_SOUND_PAN(panel),
                                                     0);
                        panel->controlsRow--;
                    }
                } else if (current->repeatedButtons & MENU_STICK_DOWN) {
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
                        current = &input[g_nFrontendActiveControllerPort];
                        if (current->pressedButtons & CONT_A) {
                            QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                         1.0f,
                                                         SELECTION_MENU_SOUND_VOLUME,
                                                         SELECT_SOUND_PAN(panel),
                                                         0);
                            active = 0;
                            OpenResultRecordNameEntry(panel->profile, 0, 0, 0);
                        } else if (current->pressedButtons & (CONT_B | CONT_G | CONT_R)) {
                            QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                         1.0f,
                                                         SELECTION_MENU_SOUND_VOLUME,
                                                         SELECT_SOUND_PAN(panel),
                                                         0);
                            panel->controlsOpen = 0;
                        }
                        break;
                    case SELECT_CONTROL_SPEED:
                    case SELECT_CONTROL_FORCED_MOVEMENT:
                    case SELECT_CONTROL_SECONDARY:
                    case SELECT_CONTROL_BOOST:
                    case SELECT_CONTROL_PRIMARY_FIRE:
                    case SELECT_CONTROL_WEAPON_FIRE:
                    case SELECT_CONTROL_CAMERA:
                    case SELECT_CONTROL_LABELS: {
                        MenuControllerInput *pad;

                        row = panel->controlsRow;
                        button = 1;
                        bindings = panel->profile->bindings.buttons;
                        pad = &input[g_nFrontendActiveControllerPort];
                        pressedButtons = pad->pressedButtons;
                        for (; button <= SELECTION_PHYSICAL_BUTTON_MASK; button <<= 1) {
                            if (pressedButtons & button) {
                                break;
                            }
                        }
                        if (button <= SELECTION_PHYSICAL_BUTTON_MASK) {
                            s32 binding;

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

                            for (binding = 0; binding < SELECTION_ASSIGNABLE_CONTROLS; binding++) {
                                if (bindings[binding] == (u32)button) {
                                    bindings[binding] = *selectedBinding;
                                    break;
                                }
                            }
                            *selectedBinding = button;
                        }
                        break;
                    }
                    case SELECT_CONTROL_RESET:
                        current = &input[g_nFrontendActiveControllerPort];
                        if (current->pressedButtons & CONT_A) {
                            QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                         1.0f,
                                                         SELECTION_MENU_SOUND_VOLUME,
                                                         SELECT_SOUND_PAN(panel),
                                                         0);
                            panel->profile->bindings.actions = g_sPlayerControlResetMapping;
                        } else if (current->pressedButtons & (CONT_B | CONT_G | CONT_R)) {
                            QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                         1.0f,
                                                         SELECTION_MENU_SOUND_VOLUME,
                                                         SELECT_SOUND_PAN(panel),
                                                         0);
                            panel->controlsOpen = 0;
                        }
                        break;
                    case SELECT_CONTROL_CLOSE:
                        current = &input[g_nFrontendActiveControllerPort];
                        if (current->pressedButtons & (CONT_A | CONT_B | CONT_G | CONT_R)) {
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
            } else {
                MenuControllerInput *port = &input[g_nFrontendActiveControllerPort];

                if (port->pressedButtons & (CONT_B | CONT_G)) {
                    if (g_nVehicleSelectionPlayerCount > g_nVehicleSelectionMinimumPlayers ||
                        g_nVehicleSelectionExitAllowed) {
                        QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                     1.0f,
                                                     SELECTION_MENU_SOUND_VOLUME,
                                                     SELECT_SOUND_PAN(panel),
                                                     0);
                        if (g_nVehicleSelectionPlayerCount >
                                SELECT_MAX(g_nVehicleSelectionMinimumPlayers, 1) &&
                            ((g_sPhysicsRaceConfiguration.mode !=
                                  SELECTION_FIRST_PROGRESSION_SERIES &&
                              g_sPhysicsRaceConfiguration.mode !=
                                  SELECTION_SECOND_PROGRESSION_SERIES &&
                              g_sPhysicsRaceConfiguration.mode !=
                                  SELECTION_THIRD_PROGRESSION_SERIES) ||
                             panel->controllerIndex > 0)) {
                            panel->state = SELECT_PANEL_HIDDEN;
                            g_nVehicleSelectionPlayerCount--;
                            ArrangeVehicleSelectionPanels(-1, 0);
                        } else {
                            g_nVehicleSelectionExitRequested = 1;
                        }
                    }
                } else if (port->pressedButtons & (CONT_A | CONT_START)) {
                    QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                 1.0f,
                                                 SELECTION_MENU_SOUND_VOLUME,
                                                 SELECT_SOUND_PAN(panel),
                                                 0);
                    panel->state = SELECT_PANEL_READY;
                } else if (port->repeatedButtons &
                           (MENU_STICK_RIGHT | MENU_STICK_UP | CONT_UP | CONT_RIGHT)) {
                    QueueSoundEffectWithControls(
                        SELECTION_VEHICLE_SOUND,
                        1.0f,
                        SELECTION_BROWSE_SOUND_BASE +
                            (panel->previewOpacity << SELECTION_BROWSE_SOUND_SHIFT),
                        SELECT_SOUND_PAN(panel),
                        0);
                    panel->profile->identity.vehicleIndex++;
                    if (panel->profile->identity.vehicleIndex >=
                        g_nVehicleSelectionAvailableVehicles) {
                        panel->profile->identity.vehicleIndex = 0;
                    }
                } else if (port->repeatedButtons &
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
                } else if (port->pressedButtons & CONT_L) {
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
                } else if (port->pressedButtons & CONT_R) {
                    QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                 1.0f,
                                                 SELECTION_OPTION_SOUND_VOLUME,
                                                 SELECT_SOUND_PAN(panel),
                                                 0);
                    panel->controlsOpen = 1;
                }
            }
        } else if (panel->state == SELECT_PANEL_READY) {
            current = &input[g_nFrontendActiveControllerPort];
            if (current->pressedButtons & (CONT_B | CONT_G)) {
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
        panel->controlsOpacity =
            SELECTION_OPACITY_MAX - panel->controlsOpacity < SELECTION_CONTROLS_FADE_STEP ?
                SELECTION_OPACITY_MAX :
                panel->controlsOpacity + SELECTION_CONTROLS_FADE_STEP;
    } else {
        panel->controlsOpacity = panel->controlsOpacity < SELECTION_CONTROLS_FADE_STEP ?
                                     0 :
                                     panel->controlsOpacity - SELECTION_CONTROLS_FADE_STEP;
    }
    if (panel->state == SELECT_PANEL_BROWSING && !panel->controlsOpen) {
        if (panel->displayedVehicle != panel->profile->identity.vehicleIndex) {
            if (panel->previewOpacity > SELECTION_VEHICLE_FADE_STEP) {
                panel->previewOpacity -= SELECTION_VEHICLE_FADE_STEP;
            } else {
                panel->displayedVehicle = panel->profile->identity.vehicleIndex;
            }
        } else if (panel->previewOpacity < SELECTION_OPACITY_MAX) {
            panel->previewOpacity =
                SELECTION_OPACITY_MAX - panel->previewOpacity < SELECTION_VEHICLE_FADE_STEP ?
                    SELECTION_OPACITY_MAX :
                    panel->previewOpacity + SELECTION_VEHICLE_FADE_STEP;
        }
        if (panel->displayedVehicle >= 0) {
            if (panel->statisticsOpacity < SELECTION_OPACITY_MAX) {
                panel->statisticsOpacity =
                    SELECTION_OPACITY_MAX - panel->statisticsOpacity < SELECTION_VEHICLE_FADE_STEP ?
                        SELECTION_OPACITY_MAX :
                        panel->statisticsOpacity + SELECTION_VEHICLE_FADE_STEP;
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
            panel->statisticsOpacity = panel->statisticsOpacity < SELECTION_STATS_FADE_STEP ?
                                           0 :
                                           panel->statisticsOpacity - SELECTION_STATS_FADE_STEP;
        }
    } else if (!panel->controlsOpen) {
        panel->displayedVehicle = panel->profile->identity.vehicleIndex;
        if (panel->previewOpacity > SELECTION_READY_PREVIEW_OPACITY) {
            panel->previewOpacity -= SELECTION_READY_PREVIEW_FADE_STEP;
        }
        if (panel->previewOpacity < SELECTION_READY_PREVIEW_OPACITY) {
            panel->previewOpacity += SELECTION_READY_PREVIEW_FADE_STEP;
        }
        panel->statisticsOpacity = panel->statisticsOpacity < SELECTION_STATS_FADE_STEP ?
                                       0 :
                                       panel->statisticsOpacity - SELECTION_STATS_FADE_STEP;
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
        current = &input[g_nFrontendActiveControllerPort];
        if (current->heldButtons & CONT_C) {
            panel->pitchVelocity -= SELECTION_ROTATION_INPUT_STEP;
        }
        current = &input[g_nFrontendActiveControllerPort];
        if (current->heldButtons & CONT_F) {
            panel->pitchVelocity += SELECTION_ROTATION_INPUT_STEP;
        }
    }
    panel->pitchVelocity =
        (panel->pitchVelocity * SELECTION_PITCH_INERTIA + 1.0f) * (SELECTION_PITCH_DAMPING);
    if (active) {
        current = &input[g_nFrontendActiveControllerPort];
        if (current->heldButtons & CONT_E) {
            panel->yawVelocity -= SELECTION_ROTATION_INPUT_STEP;
        }
        current = &input[g_nFrontendActiveControllerPort];
        if (current->heldButtons & CONT_D) {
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
        speed = panel->yawVelocity;
        amount *= SELECTION_YAW_CENTERING;
        speed -= amount;
        panel->yawVelocity = speed;
        panel->yaw -= amount;
    } else {
        speed = panel->yawVelocity;
        amount *= SELECTION_YAW_CENTERING;
        speed += amount;
        panel->yawVelocity = speed;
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

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(value, minimum, maximum)                                                             \
    (MIN(value, maximum) <= (minimum) ? (minimum) : MIN(value, maximum))

void RenderVehicleSelectionModelPreview(RacerPhysicsModelCandidate *model,
                                        Lights7 *lights,
                                        s32 opacity,
                                        s32 ticks,
                                        f32 roll,
                                        f32 pitch,
                                        f32 yaw,
                                        f32 x,
                                        f32 y,
                                        f32 z,
                                        f32 scale,
                                        s32 left,
                                        s32 right,
                                        s32 top,
                                        s32 bottom,
                                        s32 scanMode) {
    Mtx reflection;
    Mtx view;
    Mtx projection;
    Mtx center;
    Mtx rollMatrix;
    Mtx pitchMatrix;
    Mtx yawMatrix;
    Mtx placement;
    u16 perspectiveNormalization;
    MenuGraphicsFrame *pool;
    Mtx *modelTransform;
    Mtx *viewProjection;
    Mtx *frontOrigin;
    Mtx *rearOrigin;
    Mtx *mirrorTransform;
    s32 i;
    s32 materialRed;
    s32 materialGreen;
    s32 materialBlue;

    pool = g_pMenuGraphicsFrame;
    x = (x * PREVIEW_SCREEN_SCALE + PREVIEW_SCREEN_CENTER_X) * PREVIEW_SCREEN_DIVISOR;
    y = (y * PREVIEW_SCREEN_SCALE + PREVIEW_SCREEN_CENTER_Y) * PREVIEW_SCREEN_DIVISOR;
    modelTransform = &pool->matrices[pool->matrixCount++];
    viewProjection = &pool->matrices[pool->matrixCount++];
    frontOrigin = &pool->matrices[pool->matrixCount++];
    rearOrigin = &pool->matrices[pool->matrixCount++];
    mirrorTransform = &pool->matrices[pool->matrixCount++];
    guPerspective((u32 *)&projection,
                  &perspectiveNormalization,
                  PREVIEW_FIELD_OF_VIEW,
                  PREVIEW_ASPECT,
                  PREVIEW_NEAR_PLANE,
                  PREVIEW_FAR_PLANE,
                  PREVIEW_PROJECTION_SCALE);
    guLookAt((u32 *)&view,
             PREVIEW_SCREEN_CENTER_X,
             PREVIEW_EYE_Y,
             PREVIEW_EYE_Z,
             PREVIEW_SCREEN_CENTER_X,
             PREVIEW_SCREEN_CENTER_Y,
             0,
             0,
             PREVIEW_UP_Y,
             0);
    guMtxCatL((u32 *)&view, (u32 *)&projection, (u32 *)viewProjection);
    guTranslate(
        &center,
        -(model->chassisOrigins[0][0] + model->chassisOrigins[1][0]) * PREVIEW_MIDPOINT_SCALE,
        -(model->chassisOrigins[0][1] + model->chassisOrigins[1][1]) * PREVIEW_MIDPOINT_SCALE,
        -(model->chassisOrigins[0][2] + model->chassisOrigins[1][2]) * PREVIEW_MIDPOINT_SCALE);
    guRotateRPY((u32 *)&rollMatrix, roll, 0, 0);
    guRotateRPY((u32 *)&pitchMatrix, 0, pitch, 0);
    guRotateRPY((u32 *)&yawMatrix, 0, 0, yaw + PREVIEW_HALF_TURN);
    guPosition(
        (u32 *)&placement,
        0,
        0,
        0,
        scale,
        x + (model->chassisOrigins[0][0] + model->chassisOrigins[1][0]) * PREVIEW_MIDPOINT_SCALE,
        y + (model->chassisOrigins[0][1] + model->chassisOrigins[1][1]) * PREVIEW_MIDPOINT_SCALE -
            PREVIEW_VERTICAL_OFFSET,
        z + (model->chassisOrigins[0][2] + model->chassisOrigins[1][2]) * PREVIEW_MIDPOINT_SCALE);
    guMtxCatL((u32 *)&center, (u32 *)&yawMatrix, (u32 *)modelTransform);
    guMtxCatL((u32 *)modelTransform, (u32 *)&pitchMatrix, (u32 *)modelTransform);
    guMtxCatL((u32 *)modelTransform, (u32 *)&rollMatrix, (u32 *)modelTransform);
    guMtxCatL((u32 *)modelTransform, (u32 *)&placement, (u32 *)modelTransform);
    guTranslate(frontOrigin,
                model->chassisOrigins[0][0],
                model->chassisOrigins[0][1],
                model->chassisOrigins[0][2]);
    guTranslate(rearOrigin,
                model->chassisOrigins[1][0],
                model->chassisOrigins[1][1],
                model->chassisOrigins[1][2]);
    guMtxCatL((u32 *)&center, (u32 *)&yawMatrix, (u32 *)mirrorTransform);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&pitchMatrix, (u32 *)mirrorTransform);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&rollMatrix, (u32 *)mirrorTransform);
    guScale((u32 *)&pitchMatrix, 1, PREVIEW_UP_Y, 1);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&pitchMatrix, (u32 *)mirrorTransform);
    guTranslate(&center, 0, PREVIEW_MIRROR_TRANSLATION, 0);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&center, (u32 *)mirrorTransform);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&placement, (u32 *)mirrorTransform);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              viewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    lights->a.l.col[0] = lights->a.l.colc[0] = 0;
    lights->a.l.col[1] = lights->a.l.colc[1] = 0;
    lights->a.l.col[2] = lights->a.l.colc[2] = 0;
    lights->l[0].l.col[0] = lights->l[0].l.colc[0] = PREVIEW_WHITE_LIGHT_COLOR;
    lights->l[0].l.col[1] = lights->l[0].l.colc[1] = PREVIEW_WHITE_LIGHT_COLOR;
    lights->l[0].l.col[2] = lights->l[0].l.colc[2] = PREVIEW_WHITE_LIGHT_COLOR;
    lights->l[0].l.dir[0] = PREVIEW_FIRST_LIGHT_X;
    lights->l[0].l.dir[1] = PREVIEW_FIRST_LIGHT_Y;
    lights->l[0].l.dir[2] = PREVIEW_FIRST_LIGHT_Z;
    lights->l[1].l.col[0] = lights->l[1].l.colc[0] =
        (s32)((f64)sinf((f32)((f32)ticks * PREVIEW_LIGHT_RED_PHASE_STEP)) *
                  PREVIEW_LIGHT_COLOR_RANGE +
              PREVIEW_LIGHT_COLOR_RANGE);
    lights->l[1].l.col[1] = lights->l[1].l.colc[1] =
        (s32)((f64)sinf((f32)((f32)ticks * PREVIEW_LIGHT_GREEN_PHASE_STEP)) *
                  PREVIEW_LIGHT_COLOR_RANGE +
              PREVIEW_LIGHT_COLOR_RANGE);
    lights->l[1].l.col[2] = lights->l[1].l.colc[2] =
        (s32)((f64)sinf((f32)((f32)ticks * PREVIEW_LIGHT_BLUE_PHASE_STEP)) *
                  PREVIEW_LIGHT_COLOR_RANGE +
              PREVIEW_LIGHT_COLOR_RANGE);
    lights->l[1].l.dir[0] = PREVIEW_SECOND_LIGHT_X;
    lights->l[1].l.dir[1] = PREVIEW_SECOND_LIGHT_Y;
    lights->l[1].l.dir[2] = PREVIEW_SECOND_LIGHT_Z;
    lights->l[2].l.col[0] = lights->l[2].l.colc[0] = PREVIEW_DIM_LIGHT_COLOR;
    lights->l[2].l.col[1] = lights->l[2].l.colc[1] = PREVIEW_DIM_LIGHT_COLOR;
    lights->l[2].l.col[2] = lights->l[2].l.colc[2] = PREVIEW_DIM_LIGHT_COLOR;
    lights->l[2].l.dir[0] = PREVIEW_THIRD_LIGHT_X;
    lights->l[2].l.dir[1] = PREVIEW_THIRD_LIGHT_Y;
    lights->l[2].l.dir[2] = PREVIEW_THIRD_LIGHT_Z;
    for (i = PREVIEW_ACTIVE_LIGHT_COUNT; i < NUMLIGHTS_7; ++i) {
        lights->l[i].l.col[0] = lights->l[i].l.colc[0] = 0;
        lights->l[i].l.col[1] = lights->l[i].l.colc[1] = 0;
        lights->l[i].l.col[2] = lights->l[i].l.colc[2] = 0;
        lights->l[i].l.dir[0] = 0;
        lights->l[i].l.dir[1] = 0;
        lights->l[i].l.dir[2] = 0;
    }
    gSPSetLights7(g_pGraphicsCommandWriteCursor++, *lights);
    materialRed = (s32)((f64)sinf((f32)((f32)ticks * PREVIEW_MATERIAL_RED_PHASE_STEP)) *
                            PREVIEW_MATERIAL_COLOR_RANGE +
                        PREVIEW_MATERIAL_COLOR_CENTER);
    materialGreen = (s32)((f64)sinf((f32)((f32)ticks * PREVIEW_MATERIAL_GREEN_PHASE_STEP)) *
                              PREVIEW_MATERIAL_COLOR_RANGE +
                          PREVIEW_MATERIAL_COLOR_CENTER);
    materialBlue = (s32)((f64)sinf((f32)((f32)ticks * PREVIEW_MATERIAL_BLUE_PHASE_STEP)) *
                             PREVIEW_MATERIAL_COLOR_RANGE +
                         PREVIEW_MATERIAL_COLOR_CENTER);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               PREVIEW_TEXTURE_SCALE,
               PREVIEW_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, PREVIEW_REFLECTION_RENDER_MODE, 0);
    gDPSetCombineMode(
        g_pGraphicsCommandWriteCursor++, PREVIEW_CC_TEXTURE_ALPHA, PREVIEW_CC_ENVIRONMENT_BLEND);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    0,
                    0,
                    0,
                    opacity / PREVIEW_REFLECTION_OPACITY_DIVISOR);
    gDPSetEnvColor(g_pGraphicsCommandWriteCursor++,
                   materialRed,
                   materialGreen,
                   materialBlue,
                   PREVIEW_ENVIRONMENT_ALPHA);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK);
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_NOISE);
    gDPSetAlphaDither(g_pGraphicsCommandWriteCursor++, G_AD_NOISE);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, PREVIEW_REFLECTION_DEPTH, 0);
    gSPFogPosition(g_pGraphicsCommandWriteCursor++,
                   PREVIEW_FOG_NEAR - opacity / PREVIEW_FOG_OPACITY_DIVISOR,
                   PREVIEW_FOG_FAR);
    gDPSetFogColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, PREVIEW_WHITE_LIGHT_COLOR);
    guLookAtReflect(&reflection,
                    &g_adViewportReflections[0][0],
                    PREVIEW_SCREEN_CENTER_X,
                    PREVIEW_EYE_Y,
                    PREVIEW_EYE_Z,
                    x,
                    y,
                    z,
                    0,
                    PREVIEW_UP_Y,
                    0);
    gSPLookAt(g_pGraphicsCommandWriteCursor++, &g_adViewportReflections[0][0]);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_BASE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_TEXTURE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_SHADE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              mirrorTransform,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->secondaryChassisDisplayList);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, frontOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->frontChassisDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, rearOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->rearHighDetailDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT);
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_MAGICSQ);
    gDPSetAlphaDither(g_pGraphicsCommandWriteCursor++, G_AD_NOISE);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              modelTransform,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (opacity < PREVIEW_WHITE_LIGHT_COLOR) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, VIEWPORT_CLOAK_DEPTH_RENDER_MODE, 0);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, VIEWPORT_CC_DEPTH_PASS, VIEWPORT_CC_COLOR_PASS);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->secondaryChassisDisplayList);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, frontOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->frontChassisDisplayList);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, rearOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->rearHighDetailDisplayList);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    }
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_TEXTURE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    if (model->palette != 0) {
        gDPLoadTLUT_pal16(
            g_pAlternateDisplayListCursor++, VIEWPORT_ANIMATED_TEXTURE_PALETTE, model->palette);
        gDPSetTextureImage(g_pAlternateDisplayListCursor++,
                           G_IM_FMT_RGBA,
                           G_IM_SIZ_16b,
                           1,
                           model->animatedTexture);
        gDPSetTile(g_pAlternateDisplayListCursor++,
                   G_IM_FMT_RGBA,
                   G_IM_SIZ_16b,
                   0,
                   VIEWPORT_ANIMATED_TEXTURE_TMEM_WORD,
                   G_TX_LOADTILE,
                   0,
                   G_TX_WRAP,
                   VIEWPORT_ANIMATED_TEXTURE_MASK_T,
                   0,
                   G_TX_WRAP,
                   VIEWPORT_ANIMATED_TEXTURE_MASK_S,
                   VIEWPORT_SLOW_TEXTURE_SHIFT);
        gDPLoadSync(g_pAlternateDisplayListCursor++);
        gDPLoadBlock(g_pAlternateDisplayListCursor++,
                     G_TX_LOADTILE,
                     0,
                     0,
                     VIEWPORT_ANIMATED_TEXTURE_WIDTH * VIEWPORT_ANIMATED_TEXTURE_HEIGHT / 4 - 1,
                     CALC_DXT_4b(VIEWPORT_ANIMATED_TEXTURE_WIDTH));
        gDPPipeSync(g_pAlternateDisplayListCursor++);
        gDPSetTile(g_pAlternateDisplayListCursor++,
                   G_IM_FMT_RGBA,
                   G_IM_SIZ_4b,
                   TXL2WORDS_4b(VIEWPORT_ANIMATED_TEXTURE_WIDTH),
                   VIEWPORT_ANIMATED_TEXTURE_TMEM_WORD,
                   VIEWPORT_ANIMATED_TEXTURE_TILE,
                   VIEWPORT_ANIMATED_TEXTURE_PALETTE,
                   G_TX_WRAP,
                   VIEWPORT_ANIMATED_TEXTURE_MASK_T,
                   0,
                   G_TX_WRAP,
                   VIEWPORT_ANIMATED_TEXTURE_MASK_S,
                   VIEWPORT_SLOW_TEXTURE_SHIFT);
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       VIEWPORT_ANIMATED_TEXTURE_TILE,
                       0,
                       0,
                       (VIEWPORT_ANIMATED_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (VIEWPORT_ANIMATED_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        gDPSetCombineMode(
            g_pAlternateDisplayListCursor++, PREVIEW_CC_TEXTURE_REFLECTION, PREVIEW_CC_SHADE);
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_SHADE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    gDPSetCombineMode(g_pAlternateDisplayListCursor++, PREVIEW_CC_TEXTURE, PREVIEW_CC_SHADE);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if (opacity < PREVIEW_WHITE_LIGHT_COLOR) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, VIEWPORT_CLOAK_COLOR_RENDER_MODE, 0);
    } else {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, PREVIEW_OPAQUE_RENDER_MODE, 0);
    }
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, PREVIEW_CC_TEXTURE, PREVIEW_CC_SHADE);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, opacity);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->secondaryChassisDisplayList);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, frontOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->frontChassisDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, rearOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->rearHighDetailDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               PREVIEW_FULL_TEXTURE_SCALE,
               PREVIEW_FULL_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_LIGHTING | G_FOG | G_CULL_BACK);
    if (scanMode != PREVIEW_SCAN_NONE) {
        Mtx scanRotation;
        Mtx *scanMatrix;
        Mtx *scanPlacement;
        MenuGraphicsFrame *scanPool;
        f32 scanRoll;
        s32 scanAlpha;
        s32 scanColor;
        s32 transitionAlpha;
        s32 firstTransitionAlpha;
        s32 firstScanPosition;
        s32 secondScanPosition;
        s32 firstTextureAlpha;
        s32 secondTextureAlpha;
        u8 *scanTexture;

        scanPool = g_pMenuGraphicsFrame;
        scanPlacement = &scanPool->matrices[scanPool->matrixCount++];
        guPosition((u32 *)scanPlacement, 0, 0, 0, scale, x, y, z);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  scanPlacement,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, PREVIEW_SCAN_RENDER_MODE, 0);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, PREVIEW_CC_SCAN_SHADE, PREVIEW_CC_SCAN_SHADE);
        gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT | G_CULL_BACK);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      MAX(left + PREVIEW_SCAN_INSET, 0),
                      MAX(top + PREVIEW_SCAN_INSET, 0),
                      MIN(right - 1, PREVIEW_SCREEN_WIDTH),
                      MIN(bottom - 1, PREVIEW_SCREEN_HEIGHT));
        scanAlpha = CLAMP((f32)((PREVIEW_WHITE_LIGHT_COLOR - opacity) / PREVIEW_SCAN_FADE_DIVISOR +
                                PREVIEW_SCAN_MINIMUM_ALPHA) /
                              scale,
                          0,
                          PREVIEW_SCAN_ALPHA_MAXIMUM);
        scanColor = (PREVIEW_WHITE_LIGHT_COLOR - opacity) * PREVIEW_SCAN_COLOR_SCALE /
                    PREVIEW_SCAN_COLOR_DIVISOR;
        transitionAlpha =
            CLAMP(PREVIEW_SCAN_TRANSITION_ALPHA_SCALE / scale, 0, PREVIEW_SCAN_ALPHA_MAXIMUM);
        firstScanPosition = (ticks % PREVIEW_SCAN_FIRST_PERIOD) * PREVIEW_SCAN_TRAVEL_STEP -
                            PREVIEW_SCAN_FIRST_OFFSET;
        secondScanPosition = (ticks % PREVIEW_SCAN_SECOND_PERIOD) * PREVIEW_SCAN_TRAVEL_STEP -
                             PREVIEW_SCAN_SECOND_OFFSET;
        switch ((u32)scanMode) {
        case PREVIEW_SCAN_REPEATING:
            firstTransitionAlpha = transitionAlpha * 2 / 3;
            scanMatrix = &g_pMenuGraphicsFrame->matrices[g_pMenuGraphicsFrame->matrixCount++];
            guTranslate(&reflection,
                        0,
                        0,
                        (ticks % PREVIEW_SCAN_THIRD_PERIOD) * PREVIEW_SCAN_THIRD_STEP -
                            PREVIEW_SCAN_THIRD_OFFSET);
            guRotateRPY((u32 *)&scanRotation, 0, 0, 0);
            guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_SCAN_REPEAT_RED,
                            PREVIEW_SCAN_REPEAT_GREEN,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            firstTransitionAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            scanPool = g_pMenuGraphicsFrame;
            scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
            guTranslate(&reflection, 0, 0, firstScanPosition);
            guRotateRPY((u32 *)&scanRotation, -PREVIEW_SCAN_QUARTER_TURN, 0, 0);
            guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_SCAN_REPEAT_LIGHT,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_SCAN_REPEAT_LIGHT,
                            transitionAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            scanPool = g_pMenuGraphicsFrame;
            scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
            guTranslate(&reflection, 0, 0, secondScanPosition);
            guRotateRPY((u32 *)&scanRotation, 0, PREVIEW_SCAN_QUARTER_TURN, 0);
            guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_SCAN_REPEAT_LIGHT,
                            transitionAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            break;
        case PREVIEW_SCAN_NEGATIVE_ROTATION:
            scanPool = g_pMenuGraphicsFrame;
            scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
            guTranslate(&reflection, 0, 0, -opacity / 3);
            guRotateRPY((u32 *)&scanRotation, 0, 0, 0);
            guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            scanColor,
                            scanColor,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            scanAlpha /= 2;
            scanPool = g_pMenuGraphicsFrame;
            scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
            guTranslate(&reflection, 0, 0, opacity / 2);
            guRotateRPY((u32 *)&scanRotation, 0, -PREVIEW_SCAN_QUARTER_TURN, 0);
            guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            scanColor,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanColor,
                            scanAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            guTranslate(&reflection, 0, 0, opacity / 2);
            scanPool = g_pMenuGraphicsFrame;
            scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
            scanRoll = -PREVIEW_SCAN_QUARTER_TURN;
            goto drawLastTransitionScan;
        case PREVIEW_SCAN_POSITIVE_ROTATION:
            scanPool = g_pMenuGraphicsFrame;
            scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
            guTranslate(&reflection, 0, 0, -opacity / 3);
            guRotateRPY((u32 *)&scanRotation, 0, 0, 0);
            guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            scanColor,
                            scanColor,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            scanAlpha /= 2;
            scanPool = g_pMenuGraphicsFrame;
            scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
            guTranslate(&reflection, 0, 0, opacity / 2);
            guRotateRPY((u32 *)&scanRotation, 0, PREVIEW_SCAN_QUARTER_TURN, 0);
            guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            scanColor,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanColor,
                            scanAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            scanPool = g_pMenuGraphicsFrame;
            scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
            guTranslate(&reflection, 0, 0, opacity / 2);
            scanRoll = PREVIEW_SCAN_QUARTER_TURN;
        drawLastTransitionScan:
            guRotateRPY((u32 *)&scanRotation, scanRoll, 0, 0);
            guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanColor,
                            scanAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            break;
        }
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
        gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_NONE);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, PREVIEW_SCAN_TEXTURE_RENDER_MODE, 0);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                          PREVIEW_CC_SCAN_TEXTURE,
                          PREVIEW_CC_SCAN_TEXTURE_ALPHA);
        scanTexture = GetResourceHandlePointer(g_wVehicleSelectionTextureHandle);
        firstTextureAlpha = firstScanPosition * PREVIEW_SCAN_TEXTURE_ALPHA_STEP;
        if (firstTextureAlpha < 0) {
            firstTextureAlpha = -firstTextureAlpha;
        }
        firstTextureAlpha = MAX(PREVIEW_WHITE_LIGHT_COLOR - firstTextureAlpha, 0);
        secondTextureAlpha = secondScanPosition * PREVIEW_SCAN_TEXTURE_ALPHA_STEP;
        if (secondTextureAlpha < 0) {
            secondTextureAlpha = -secondTextureAlpha;
        }
        secondTextureAlpha = MAX(PREVIEW_WHITE_LIGHT_COLOR - secondTextureAlpha, 0);
        firstTextureAlpha = firstTextureAlpha * opacity / PREVIEW_WHITE_LIGHT_COLOR;
        secondTextureAlpha = secondTextureAlpha * opacity / PREVIEW_WHITE_LIGHT_COLOR;
        gDPSetTextureImage(
            g_pGraphicsCommandWriteCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, scanTexture);
        gDPSetTile(g_pGraphicsCommandWriteCursor++,
                   G_IM_FMT_I,
                   G_IM_SIZ_16b,
                   0,
                   0,
                   G_TX_LOADTILE,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0);
        gDPLoadSync(g_pGraphicsCommandWriteCursor++);
        gDPLoadBlock(g_pGraphicsCommandWriteCursor++,
                     G_TX_LOADTILE,
                     0,
                     0,
                     PREVIEW_SCAN_TEXTURE_WIDTH * PREVIEW_SCAN_TEXTURE_HEIGHT / 4 - 1,
                     CALC_DXT_4b(PREVIEW_SCAN_TEXTURE_WIDTH));
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetTile(g_pGraphicsCommandWriteCursor++,
                   G_IM_FMT_I,
                   G_IM_SIZ_4b,
                   TXL2WORDS_4b(PREVIEW_SCAN_TEXTURE_WIDTH),
                   0,
                   G_TX_RENDERTILE,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0);
        gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                       G_TX_RENDERTILE,
                       0,
                       0,
                       (PREVIEW_SCAN_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (PREVIEW_SCAN_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        gDPSetTextureImage(g_pGraphicsCommandWriteCursor++,
                           G_IM_FMT_I,
                           G_IM_SIZ_16b,
                           1,
                           scanTexture + PREVIEW_SCAN_TEXTURE_BYTES);
        gDPSetTile(g_pGraphicsCommandWriteCursor++,
                   G_IM_FMT_I,
                   G_IM_SIZ_16b,
                   0,
                   PREVIEW_SCAN_SECOND_TEXTURE_TMEM,
                   G_TX_LOADTILE,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0);
        gDPLoadSync(g_pGraphicsCommandWriteCursor++);
        gDPLoadBlock(g_pGraphicsCommandWriteCursor++,
                     G_TX_LOADTILE,
                     0,
                     0,
                     PREVIEW_SCAN_TEXTURE_WIDTH * PREVIEW_SCAN_TEXTURE_HEIGHT / 4 - 1,
                     CALC_DXT_4b(PREVIEW_SCAN_TEXTURE_WIDTH));
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetTile(g_pGraphicsCommandWriteCursor++,
                   G_IM_FMT_I,
                   G_IM_SIZ_4b,
                   TXL2WORDS_4b(PREVIEW_SCAN_TEXTURE_WIDTH),
                   PREVIEW_SCAN_SECOND_TEXTURE_TMEM,
                   VIEWPORT_ANIMATED_TEXTURE_TILE,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0);
        gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                       VIEWPORT_ANIMATED_TEXTURE_TILE,
                       0,
                       0,
                       (PREVIEW_SCAN_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (PREVIEW_SCAN_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                       VIEWPORT_ANIMATED_TEXTURE_TILE,
                       ticks,
                       ticks * PREVIEW_SCAN_SCROLL_RATE,
                       0,
                       0);
        scanPool = g_pMenuGraphicsFrame;
        scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
        guTranslate(&reflection, 0, 0, firstScanPosition);
        guRotateRPY((u32 *)&scanRotation, -PREVIEW_SCAN_QUARTER_TURN, 0, 0);
        guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, scanMatrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        0,
                        PREVIEW_WHITE_LIGHT_COLOR,
                        0,
                        firstTextureAlpha);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewTexturedScanPlane);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        scanPool = g_pMenuGraphicsFrame;
        scanMatrix = &scanPool->matrices[scanPool->matrixCount++];
        guTranslate(&reflection, 0, 0, secondScanPosition);
        guRotateRPY((u32 *)&scanRotation, 0, PREVIEW_SCAN_QUARTER_TURN, 0);
        guMtxCatL((u32 *)&reflection, (u32 *)&scanRotation, (u32 *)scanMatrix);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, scanMatrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        0,
                        PREVIEW_WHITE_LIGHT_COLOR,
                        0,
                        secondTextureAlpha);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewTexturedScanPlane);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
        gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
        gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      MAX(left + PREVIEW_PANEL_INSET, 0),
                      MAX(top + PREVIEW_PANEL_INSET, 0),
                      MIN(right, PREVIEW_SCREEN_WIDTH),
                      MIN(bottom, PREVIEW_SCREEN_HEIGHT));
    }
}
