#include "n64/frontend/vehicleselectioninit.h"

#include "common/memory.h"
#include "n64/frontend/selectionpanelrender.h"
#include "n64/frontend/vehicleselectionupdate.h"
#include "n64/race/raceinit.h"
#include "n64/race/racestage.h"

void InitializeVehicleSelectionScreen(void) {
    s32 index;
    s32 statistic;
    VehicleSelectionPanel *panel;
    VehicleSelectionPanel **panelStorage;

    g_nVehicleSelectionControlsHintTicks = 0;
    g_nVehicleSelectionLayoutHintTicks = 0;
    SaveHeapCheckpoint();
    for (index = 0; index < SELECTION_VEHICLE_CAPACITY; index++) {
        g_apVehicleSelectionModels[index] =
            LoadPrimaryRacerModel_8004E380(g_adRaceVehicleParameters[index]->vehicleIndex);
    }
    if (!g_sLiveGameSave.unlocks.secretRacerUnlocked) {
        g_nVehicleSelectionAvailableVehicles = VEHICLE_SELECTION_BASE_VEHICLES;
    } else if (g_sLiveGameSave.unlocks.secretRacerLevel < VEHICLE_SELECTION_FINAL_UNLOCK_LEVEL) {
        g_nVehicleSelectionAvailableVehicles = VEHICLE_SELECTION_FIRST_UNLOCK_VEHICLES;
    } else {
        g_nVehicleSelectionAvailableVehicles = SELECTION_VEHICLE_CAPACITY;
    }
    g_wVehicleSelectionTextureHandle =
        LoadResourceWithMovableHandle(VEHICLE_SELECTION_TEXTURE_RESOURCE);
    g_wVehicleSelectionStatsSpriteHandle =
        LoadResourceWithMovableHandle(VEHICLE_SELECTION_STATS_RESOURCE);
    g_wVehicleSelectionPanelsHandle = AllocateMovableResourceHandle(sizeof(VehicleSelectionPanel) *
                                                                    VEHICLE_SELECTION_PLAYER_COUNT);
    panelStorage = &g_pVehicleSelectionPanels;
    *panelStorage = GetResourceHandlePointer(g_wVehicleSelectionPanelsHandle);
    for (index = 0; index < VEHICLE_SELECTION_PLAYER_COUNT; index++) {
        VehicleSelectionPanel **panels = &g_pVehicleSelectionPanels;
        InitializeVehicleSelectionPanel(
            &(*panels)[index], g_sLiveGameSave.activeEntrantProfiles[index], index);
        if (index < g_sLiveGameSave.maximumLocalPlayers) {
            g_apVehicleSelectionPreviewSoundPanels[index] = &(*panels)[index];
            QueueCallbackSoundEffect(
                VEHICLE_SELECTION_PREVIEW_SOUND, HandleVehicleSelectionPreviewSound, 0, index);
        }
    }
    g_nVehicleSelectionPlayerCount = 0;
    for (index = 0; index < g_sLiveGameSave.raceSetupLocalPlayerCount; index++) {
        panel = &g_pVehicleSelectionPanels[index];
        panel->displayedVehicle = panel->profile->identity.vehicleIndex;
        panel->previewOpacity = 0;
        panel->statisticsOpacity = 0;
        for (statistic = SELECTION_STATISTIC_COUNT - 1; statistic >= 0; statistic--) {
            panel->statistics[statistic] = 0;
        }
        ++g_nVehicleSelectionPlayerCount;
        ++g_nVehicleSelectionControlsHintTicks;
        panel->state = SELECT_PANEL_BROWSING;
        if (g_nVehicleSelectionPlayerCount >= VEHICLE_SELECTION_LAYOUT_HINT_MIN_PLAYERS) {
            ++g_nVehicleSelectionLayoutHintTicks;
        }
        ArrangeVehicleSelectionPanels(index, 1);
    }
    g_nVehicleSelectionMinimumPlayers = g_nVehicleSelectionPlayerCount;
    g_nVehicleSelectionExitAllowed =
        g_pFrontendScreenBeforeTransition == &g_sRaceModeSelectionScreen ||
        g_pFrontendScreenBeforeTransition == &g_sTrackSelectionScreen ||
        g_pFrontendScreenBeforeTransition == &g_sTournamentRosterScreen ||
        g_pFrontendScreenBeforeTransition == &g_sTournamentBracketScreen;
    g_nVehicleSelectionExitRequested = 0;
    if (g_nVehicleSelectionPlayerCount >= VEHICLE_SELECTION_LAYOUT_HINT_MIN_PLAYERS) {
        g_nVehicleSelectionControlsHintTicks = VEHICLE_SELECTION_TIMER_DISABLED;
    }
    g_nVehicleSelectionUnusedPanelOpacity = 0;
    InitializeProceduralMenuBackground(
        1, 1.0f, 2.0f, VEHICLE_SELECTION_BACKGROUND_PALETTE, VEHICLE_SELECTION_BACKGROUND_OVERLAY);
}
