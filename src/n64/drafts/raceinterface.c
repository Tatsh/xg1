#include "n64/drafts/raceinterface.h"

#include "common/widestring.h"
#include "n64/drafts/gamesaveread.h"
#include "n64/drafts/gamescheduler.h"
#include "n64/drafts/pakdispatcher.h"
#include "n64/drafts/racecountdown.h"
#include "n64/drafts/resultsinit.h"
#include "n64/drafts/resultsmodel.h"
#include "n64/drafts/textracehud.h"
#include "n64/frontendexit.h"
#include "n64/menuworker.h"
#include "n64/namecheatartwork.h"

void PrepareRaceInterfaceTextAndCheats(s32 demo) {
    RaceProgressionStageCandidate *stages;
    s32 deficit;
    s32 place;
    u16 *format;

    FocusMenuScreen(0);
    if (demo) {
        g_nFrontendRaceSettingsOverride = 1;
        g_dwRacerInputOptions = 0;
    } else {
        g_nFrontendRaceSettingsOverride = 0;
        g_dwRacerInputOptions = g_dwSavedRuntimeFeatureFlags;
    }
    CopyWideString(g_awPauseHeading, ResolveLocalizedMenuText(RACE_INTERFACE_PAUSED_TEXT));
    CopyWideString(g_awPauseQuitQuestion,
                   ResolveLocalizedMenuText(RACE_INTERFACE_QUIT_QUESTION_TEXT));
    CopyWideString(g_awPauseRestartQuestion,
                   ResolveLocalizedMenuText(RACE_INTERFACE_RESTART_QUESTION_TEXT));
    CopyWideString(g_awPauseResumeLabel, ResolveLocalizedMenuText(RACE_INTERFACE_RESUME_TEXT));
    CopyWideString(g_awPauseQuitLabel, ResolveLocalizedMenuText(RACE_INTERFACE_QUIT_TEXT));
    CopyWideString(g_awPauseRestartLabel, ResolveLocalizedMenuText(RACE_INTERFACE_RESTART_TEXT));
    CopyWideString(g_awPauseYesLabel, ResolveLocalizedMenuText(RACE_INTERFACE_YES_TEXT));
    CopyWideString(g_awPauseNoLabel, ResolveLocalizedMenuText(RACE_INTERFACE_NO_TEXT));
    CopyWideString(g_awHudLapRecordText, ResolveLocalizedMenuText(RACE_INTERFACE_GREAT_LAP_TEXT));
    CopyWideString(g_awRaceGameOverText, ResolveLocalizedMenuText(RACE_INTERFACE_GAME_OVER_TEXT));
    g_awRaceStagePlacementMessage[0] = 0;
    if (g_nRaceSetupLocalPlayerCount == 1 &&
        ((u32)g_sPhysicsRaceConfiguration.mode - GAME_SAVE_FIRST_PROGRESSION_MODE < 2 ||
         g_sPhysicsRaceConfiguration.mode == GAME_SAVE_THIRD_PROGRESSION_MODE)) {
        stages = GetRaceModeConfigurationTable(g_sPhysicsRaceConfiguration.mode);
        if (stages[g_nRaceProgressionStageIndex + 1].trackIndex >= 0) {
            deficit = stages[g_nRaceProgressionStageIndex].targetPoints -
                      g_adActiveRaceEntrantProfiles[0]->points;
            if (deficit >= 7) {
                place = 1;
            } else if (deficit >= 6) {
                place = 2;
            } else if (deficit >= 5) {
                place = 3;
            } else if (deficit >= 4) {
                place = 4;
            } else if (deficit >= 3) {
                place = 5;
            } else if (deficit >= 2) {
                place = 6;
            } else if (deficit > 0) {
                place = 7;
            } else {
                place = RACE_INTERFACE_MAXIMUM_PLACE;
            }
            format = ResolveLocalizedMenuText(RACE_INTERFACE_QUALIFY_TEXT);
            CopyWideString(
                g_awRaceStagePlacementMessage,
                SubstituteOneWideStringArgument(
                    format, ResolveLocalizedMenuText(place + RACE_INTERFACE_ORDINAL_TEXT_BASE)));
        } else {
            CopyWideString(g_awRaceStagePlacementMessage,
                           ResolveLocalizedMenuText(RACE_INTERFACE_FINAL_RACE_TEXT));
        }
    }
    LoadNameCheatBillboardArtwork();
    if (demo) {
        if (!g_nFrontendExitVisualState) {
            g_nFrontendExitVisualState = 1;
            g_nFrontendExitVisualProgressFixed16 = 0;
        }
    } else {
        BeginControllerPakStatusPoll(g_adFrontendControllerInputs, BeginRaceInterfacePresentation);
    }
}
