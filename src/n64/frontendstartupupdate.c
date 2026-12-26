#include "n64/audioinit.h"
#include "n64/controllerpak.h"
#include "n64/drafts/gamesaveread.h"
#include "n64/drafts/menufade.h"
#include "n64/frontendstartup.h"
#include "n64/gamesave.h"
#include "n64/libultra/include/cache.h"
#include "n64/libultra/include/initialize.h"
#include "n64/resultsupdate.h"
#include "n64/romdma.h"
#include "n64/sound.h"

enum {
    FRONTEND_STARTUP_SCAN_PAKS = 0,
    FRONTEND_STARTUP_CHECK_CAPACITY = 1,
    FRONTEND_STARTUP_LOAD_SAVE = 2,
    FRONTEND_STARTUP_LOAD_OVERLAY = 3,
    FRONTEND_STARTUP_ADVANCE_OVERLAY = 4,
    FRONTEND_STARTUP_BEGIN_PRESENTATION = 5,
    FRONTEND_PRESENTATION_OPENING_STEP = 6,
    FRONTEND_PRESENTATION_CLOSING_STEP = 4,
    FRONTEND_PRESENTATION_MUSIC = 0
};

void UpdateFrontendStartupStages(void *context, s32 active) {
    s32 port;

    if (!active || IsMenuScreenPresent(g_apfnPakOperationCallbacks)) {
        return;
    }
    switch (g_nFrontendStartupStage) {
    case FRONTEND_STARTUP_SCAN_PAKS:
        BeginControllerPakPortScan(context, AdvanceStartupMenuStage);
        break;
    case FRONTEND_STARTUP_CHECK_CAPACITY:
        port = FindUsableControllerPakPort();
        if (port >= 0) {
            BeginControllerPakCapacityCheck(
                context, AdvanceStartupMenuStage, port, GetSerializedGameSaveSize());
            break;
        }
        g_nFrontendStartupStage++;
        break;
    case FRONTEND_STARTUP_LOAD_SAVE:
        port = FindUsableControllerPakPort();
        if (port >= 0) {
            BeginControllerPakSaveLoad(context, AdvanceStartupMenuStage, port, DeserializeGameSave);
            break;
        }
        g_nFrontendStartupStage++;
        break;
    case FRONTEND_STARTUP_LOAD_OVERLAY:
        if (IsMenuScreenPresent(g_apfnFrontendTransitionCallbacks)) {
            break;
        }
        LoadLzhufResourceToBuffer(kSecondaryRuntimeCompressedRomOffset, g_adSecondaryRuntimeImage);
        osWritebackDCacheAll();
        osInvalICache(g_adSecondaryRuntimeImage, (s32)g_abSecondaryRuntimeImageSize);
        /* Fall through after installing the runtime overlay. */
    case FRONTEND_STARTUP_ADVANCE_OVERLAY: {
        s32 *stage = &g_nFrontendStartupStage;

        (*stage)++;
        break;
    }
    case FRONTEND_STARTUP_BEGIN_PRESENTATION:
        SetMusicFadeDurations(0, 0);
        SetMusicMasterVolume(g_nConfiguredMusicVolume);
        RequestMusicTrack(FRONTEND_PRESENTATION_MUSIC);
        SetMenuTransitionParameters(
            0, FRONTEND_PRESENTATION_OPENING_STEP, 0, FRONTEND_PRESENTATION_CLOSING_STEP, 0);
        RequestMenuScreenTransition(&g_sScenePlaylistPresentationScreen, 0);
        break;
    default:
        break;
    }
}
