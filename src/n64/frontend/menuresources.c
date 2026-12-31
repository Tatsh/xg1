#include "n64/frontend/menuresources.h"

#include "n64/frontend/frontendstartup.h"
#include "n64/frontend/menufade.h"
#include "n64/frontend/menuquad.h"
#include "n64/frontend/menuworker.h"
#include "n64/frontend/trackselectionupdate.h"
#include "n64/graphics/proceduraltexture.h"
#include "n64/race/raceconfiguration.h"
#include "n64/resource/localization.h"
#include "n64/resource/resource.h"
#include "n64/results/postraceresults.h"
#include "n64/results/resultsmodel.h"
#include "n64/results/resultsupdate.h"
#include "n64/runtime/raceworker.h"
#include "n64/scene/scene.h"
#include "n64/scene/sceneplaylist.h"
#include "n64/text/font.h"
#include "n64/tournament/tournamentroster.h"
#include "n64/transition/transitionpattern.h"

enum {
    MENU_RESOURCES_WAVE_TABLE = 17,
    MENU_RESOURCES_OPENING_STEP = 8,
    MENU_RESOURCES_CLOSING_STEP = 4,
    MENU_RESOURCES_WHITE_RGB = 0xffffff,
    MENU_RESOURCES_SUPPRESS_MUSIC_RESTART = 0x4000,
    MENU_RESOURCES_PRESENTATION_MUSIC = 0
};

void InitializeMenuResources(s32 firstSession) {
    ResetWorkHeap();
    InitializeMovableResourceHeap();
    AllocateFontBatchBuffers();
    g_pMenuQuadBatchEntries =
        AllocatePermanentResourceBytes(sizeof(MenuQuadBatchEntry) * MENU_QUAD_BATCH_CAPACITY);
    g_pMenuGraphicsFrameBuffer0 = AllocatePermanentResourceBytes(sizeof(MenuGraphicsFrame));
    g_pMenuGraphicsFrameBuffer1 = AllocatePermanentResourceBytes(sizeof(MenuGraphicsFrame));
    g_wInterfaceStringTableResourceHandle = 0;
    LoadMenuLocalization(g_dwMenuLocalizationIdentifier);
    g_pProceduralMenuWaveTable = LoadResourceIntoPermanentStorage(MENU_RESOURCES_WAVE_TABLE);
    SetMenuTransitionParameters(TRANSITION_LEFT_TO_RIGHT,
                                MENU_RESOURCES_OPENING_STEP,
                                TRANSITION_DISSOLVE,
                                MENU_RESOURCES_CLOSING_STEP,
                                MENU_RESOURCES_WHITE_RGB);
    if (firstSession) {
        RequestMenuScreenTransition(&g_adFrontendStartupScreen, 0);
    } else {
        SetMusicFadeDurations(0, 0);
        SetMusicMasterVolume(g_sLiveGameSave.musicVolume);
        if (g_nFrontendRaceSettingsOverride) {
            g_dwFrontendSessionInitializationMarker = 1;
            g_sLiveGameSave.selectedRaceMode = g_nPreviousRaceMode;
            g_sLiveGameSave.selectedTrackIndex = g_nPreviousRaceSetupTrackIndex;
            g_sLiveGameSave.difficulty = g_nPreviousRaceDifficulty;
            g_sLiveGameSave.multiplayerVerticalSplit = g_nPreviousTwoPlayerViewportLayout;
            if (g_nPauseFrontendTransitionRequested) {
                RequestMenuScreenTransition(&g_sRaceModeSelectionScreen, 0);
            } else {
                RequestMenuScreenTransition(&g_sScenePlaylistPresentationScreen, 0);
            }
        } else if (g_nPauseFrontendTransitionRequested &&
                   g_sLiveGameSave.selectedRaceMode != GAME_SAVE_TOURNAMENT_MODE &&
                   !(g_dwSavedRuntimeFeatureFlags & MENU_RESOURCES_SUPPRESS_MUSIC_RESTART)) {
            RequestMusicTrack(MENU_RESOURCES_PRESENTATION_MUSIC);
            RequestMenuScreenTransition(&g_sScenePlaylistPresentationScreen, 0);
        } else if (g_nPauseRestartRequested) {
            AdvanceRaceModeStage();
        } else {
            RequestMenuScreenTransition(&g_sPostRaceResultsScreen, 0);
        }
    }
    g_nClearFramebufferBeforeMenuDraw = MENU_FADE_CLEAR_FRAMEBUFFER;
    g_nRumbleSuppressed = 0;
    g_nMenuWorkerFrameCounter = g_nSimulationTick;
}
