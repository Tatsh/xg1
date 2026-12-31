#include "n64/frontend/vehicleselectionupdate.h"

#include "n64/frontend/menubackground.h"

void UpdateVehicleSelectionScreen(MenuControllerInput *input, s32 active) {
    s32 readyCount = 0;
    s32 port;
    s32 previousPort;
    MenuControllerInput *controller;
    s32 panelActive;
    VehicleSelectionPanel *panel;
    s32 statistic;
    s32 playerCount;
    s32 hintTicks;

    for (port = 0; port < VEHICLE_SELECTION_PLAYER_COUNT; port++) {
        panelActive = 0;
        if (g_pVehicleSelectionPanels[port].state == SELECT_PANEL_HIDDEN) {
            if (active && !g_nVehicleSelectionExitRequested &&
                g_nVehicleSelectionPlayerCount < g_sLiveGameSave.maximumLocalPlayers &&
                (input[port].pressedButtons & (CONT_A | CONT_START))) {
                if (((u32)g_sLiveGameSave.selectedRaceMode - GAME_SAVE_FIRST_PROGRESSION_MODE < 2 ||
                     g_sLiveGameSave.selectedRaceMode == GAME_SAVE_THIRD_PROGRESSION_MODE) &&
                    port != VEHICLE_SELECTION_PROGRESSION_JOIN_PORT) {
                    continue;
                }
                QueueSoundEffectWithControls(SELECTION_LAYOUT_SOUND,
                                             1.0f,
                                             SELECTION_OPTION_SOUND_VOLUME,
                                             VEHICLE_SELECTION_SOUND_PAN,
                                             0);
                panel = &g_pVehicleSelectionPanels[port];
                panel->displayedVehicle = panel->profile->identity.vehicleIndex;
                panel->previewOpacity = 0;
                panel->statisticsOpacity = 0;
                for (statistic = SELECTION_STATISTIC_COUNT - 1; statistic >= 0; statistic--) {
                    panel->statistics[statistic] = 0;
                }
                playerCount = g_nVehicleSelectionPlayerCount;
                hintTicks = g_nVehicleSelectionControlsHintTicks;
                panel->state = SELECT_PANEL_BROWSING;
                g_nVehicleSelectionPlayerCount = playerCount + 1;
                g_nVehicleSelectionControlsHintTicks = hintTicks + 1;
                if (g_nVehicleSelectionPlayerCount >= VEHICLE_SELECTION_LAYOUT_HINT_MIN_PLAYERS) {
                    g_nVehicleSelectionLayoutHintTicks++;
                }
                ArrangeVehicleSelectionPanels(port, 0);
            }
        } else {
            previousPort = g_nFrontendActiveControllerPort;
            g_nFrontendActiveControllerPort = port;
            if (active) {
                panelActive = !g_nVehicleSelectionExitRequested;
            }
            if (!UpdateVehicleSelectionPanel(
                    &g_pVehicleSelectionPanels[port], input, panelActive)) {
                active = panelActive ? 0 : active;
            }
            g_nFrontendActiveControllerPort = previousPort;
            readyCount += g_pVehicleSelectionPanels[port].state == SELECT_PANEL_READY;
        }
    }
    if (active) {
        if (readyCount == g_nVehicleSelectionPlayerCount &&
            readyCount >= g_sLiveGameSave.minimumLocalPlayers) {
            InitializeRaceEntrantRoster(g_pVehicleSelectionPanels[0].state != SELECT_PANEL_HIDDEN,
                                        g_pVehicleSelectionPanels[1].state != SELECT_PANEL_HIDDEN,
                                        g_pVehicleSelectionPanels[2].state != SELECT_PANEL_HIDDEN,
                                        g_pVehicleSelectionPanels[3].state != SELECT_PANEL_HIDDEN);
            PrepareRaceInterfaceTextAndCheats(0);
            for (port = VEHICLE_SELECTION_PLAYER_COUNT - 1; port >= 0; port--) {
                g_apVehicleSelectionPreviewSoundPanels[port] = 0;
            }
        } else if (g_nVehicleSelectionExitAllowed) {
            if (g_nVehicleSelectionExitRequested ||
                (g_nVehicleSelectionPlayerCount <= 0 &&
                 ((controller = &input[g_nFrontendActiveControllerPort])->pressedButtons &
                  (CONT_B | CONT_G)))) {
                if (!g_nVehicleSelectionExitRequested) {
                    QueueSoundEffectWithControls(SELECTION_ACTION_SOUND,
                                                 1.0f,
                                                 SELECTION_MENU_SOUND_VOLUME,
                                                 VEHICLE_SELECTION_SOUND_PAN,
                                                 0);
                }
                SetMenuTransitionParameters(VEHICLE_SELECTION_OPEN_STYLE,
                                            VEHICLE_SELECTION_OPEN_STEP,
                                            VEHICLE_SELECTION_CLOSE_STYLE,
                                            VEHICLE_SELECTION_CLOSE_STEP,
                                            VEHICLE_SELECTION_WHITE);
                RequestMenuScreenTransition(g_pFrontendScreenBeforeTransition, 0);
                for (port = VEHICLE_SELECTION_PLAYER_COUNT - 1; port >= 0; port--) {
                    g_apVehicleSelectionPreviewSoundPanels[port] = 0;
                }
            }
        }
    }
    if (g_nVehicleSelectionPlayerCount == VEHICLE_SELECTION_OVERLAY_PLAYERS &&
        !g_nThreePlayerWidePanel) {
        if (g_nVehicleSelectionUnusedPanelOpacity < VEHICLE_SELECTION_OVERLAY_MAX) {
            g_nVehicleSelectionUnusedPanelOpacity += VEHICLE_SELECTION_OVERLAY_STEP;
        }
    } else if (g_nVehicleSelectionUnusedPanelOpacity > 0) {
        g_nVehicleSelectionUnusedPanelOpacity -= VEHICLE_SELECTION_OVERLAY_STEP;
    }
    if (g_nVehicleSelectionPlayerCount <= 0) {
        StartAnimatedLocalizedTextBanner(VEHICLE_SELECTION_JOIN_PROMPT,
                                         0,
                                         VEHICLE_SELECTION_BANNER_FROM,
                                         VEHICLE_SELECTION_BANNER_FROM,
                                         VEHICLE_SELECTION_BANNER_FROM,
                                         VEHICLE_SELECTION_BANNER_TO,
                                         VEHICLE_SELECTION_BANNER_TO,
                                         VEHICLE_SELECTION_BANNER_TO);
    }
    AdvanceProceduralMenuPatterns();
    if (g_nVehicleSelectionControlsHintTicks) {
        g_nVehicleSelectionControlsHintTicks++;
    }
    if (g_pVehicleSelectionPanels[0].controlsOpen) {
        g_nVehicleSelectionLayoutHintTicks = VEHICLE_SELECTION_TIMER_DISABLED;
    } else if (g_nVehicleSelectionLayoutHintTicks) {
        g_nVehicleSelectionLayoutHintTicks++;
    }
}
