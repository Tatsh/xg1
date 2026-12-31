#include "n64/tournament/tournamentroster.h"

#include "io.h"
#include "n64/audio/sound.h"
#include "n64/frontend/menubackground.h"
#include "n64/frontend/textentry.h"
#include "n64/race/raceconfiguration.h"
#include "n64/results/presentation.h"
#include "n64/save/gamesavestate.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

static __inline__ s32 GetSelectedEntrantIndex(void) {
    return GetSelectedMenuEntryIndex(g_adTournamentRosterEntrantEntries);
}

void UpdateTournamentRosterScreen(MenuControllerInput *input, s32 active) {
    DriverSaveProfileCandidate removed;
    s32 choice;
    s32 selected;
    s32 index;

    if (g_sLiveGameSave.tournamentEntrantCount < TOURNAMENT_MAX_ENTRANTS) {
        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_ADD_PLAYER].flags &=
            ~MENU_ENTRY_DISABLED;
    } else {
        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_ADD_PLAYER].flags |=
            MENU_ENTRY_DISABLED;
    }
    if (g_sLiveGameSave.tournamentEntrantCount > 0) {
        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_DELETE_PLAYER].flags &=
            ~MENU_ENTRY_DISABLED;
        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_RENAME_PLAYER].flags &=
            ~MENU_ENTRY_DISABLED;
    } else {
        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_DELETE_PLAYER].flags |=
            MENU_ENTRY_DISABLED;
        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_RENAME_PLAYER].flags |=
            MENU_ENTRY_DISABLED;
    }
    if (g_sLiveGameSave.tournamentEntrantCount >= TOURNAMENT_ROSTER_MIN_ENTRANTS) {
        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_START_CUP].flags &=
            ~MENU_ENTRY_DISABLED;
    } else {
        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_START_CUP].flags |=
            MENU_ENTRY_DISABLED;
    }

    if (active) {
        if (g_nTournamentRosterEditAction == TOURNAMENT_ROSTER_EDIT_NONE) {
            choice = UpdateMenuEntryInput(g_adTournamentRosterMenuEntries, input, active);
            if (choice < 0) {
                MenuControllerInput *controller = &input[g_nFrontendActiveControllerPort];
                if (controller->pressedButtons & (CONT_B | CONT_G)) {
                    QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                                 1.0f,
                                                 TOURNAMENT_ROSTER_SOUND_VOLUME,
                                                 TOURNAMENT_ROSTER_SOUND_PAN_CENTER,
                                                 0);
                    choice = TOURNAMENT_ROSTER_ENTRY_CANCEL;
                }
            }
            switch (choice) {
            case TOURNAMENT_ROSTER_ENTRY_ADD_PLAYER:
                if (g_sLiveGameSave.tournamentEntrantCount < TOURNAMENT_MAX_ENTRANTS) {
                    OpenTextEntryDialog(
                        TOURNAMENT_ROSTER_ADD_PROMPT,
                        SAVE_NAME_CHARACTERS,
                        (u8 *)g_sLiveGameSave.customRacers[g_sLiveGameSave.tournamentEntrantCount]
                            .identity.name,
                        0,
                        AdvanceTournamentRosterEntrantCount,
                        0,
                        0);
                }
                break;
            case TOURNAMENT_ROSTER_ENTRY_DELETE_PLAYER:
                if (g_sLiveGameSave.tournamentEntrantCount > 0) {
                    g_nTournamentRosterEditAction = TOURNAMENT_ROSTER_EDIT_DELETE_PLAYER;
                    g_nTournamentRosterLastEditAction = TOURNAMENT_ROSTER_EDIT_DELETE_PLAYER;
                    if (GetSelectedEntrantIndex() < 0) {
                        goto selectFirst;
                    }
                    goto checkSelection;
                }
                break;
            case TOURNAMENT_ROSTER_ENTRY_RENAME_PLAYER:
                if (g_sLiveGameSave.tournamentEntrantCount > 0) {
                    g_nTournamentRosterEditAction = TOURNAMENT_ROSTER_EDIT_RENAME_PLAYER;
                    g_nTournamentRosterLastEditAction = TOURNAMENT_ROSTER_EDIT_RENAME_PLAYER;
                    if (GetSelectedEntrantIndex() >= 0) {
                        goto checkSelection;
                    }
                selectFirst:
                    SelectMenuEntryByIndex(g_adTournamentRosterEntrantEntries, 0);
                    break;
                checkSelection:
                    if (GetSelectedEntrantIndex() >= g_sLiveGameSave.tournamentEntrantCount) {
                        SelectMenuEntryByIndex(g_adTournamentRosterEntrantEntries,
                                               MAX(0, g_sLiveGameSave.tournamentEntrantCount - 1));
                    }
                }
                break;
            case TOURNAMENT_ROSTER_ENTRY_RACE_TYPE:
                break;
            case TOURNAMENT_ROSTER_ENTRY_START_CUP:
                if (g_sLiveGameSave.tournamentEntrantCount >= TOURNAMENT_ROSTER_MIN_ENTRANTS) {
                    g_nTournamentRaceType =
                        g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_RACE_TYPE]
                            .transition.pendingChoice;
                    AdvanceRaceModeStage();
                }
                break;
            case TOURNAMENT_ROSTER_ENTRY_CANCEL:
                SetMenuTransitionParameters(TOURNAMENT_ROSTER_OPEN_STYLE,
                                            TOURNAMENT_ROSTER_OPEN_STEP,
                                            TOURNAMENT_ROSTER_CLOSE_STYLE,
                                            TOURNAMENT_ROSTER_CLOSE_STEP,
                                            TOURNAMENT_ROSTER_TRANSITION_WHITE);
                RequestMenuScreenTransition(&g_sRaceModeSelectionScreen, 0);
                break;
            }
        } else {
            choice = UpdateMenuEntryInput(g_adTournamentRosterEntrantEntries, input, active);
            if (choice < 0) {
                MenuControllerInput *controller = &input[g_nFrontendActiveControllerPort];
                if (controller->pressedButtons & (CONT_B | CONT_G)) {
                    QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                                 1.0f,
                                                 TOURNAMENT_ROSTER_SOUND_VOLUME,
                                                 TOURNAMENT_ROSTER_SOUND_PAN_CENTER,
                                                 0);
                    g_nTournamentRosterEditAction = TOURNAMENT_ROSTER_EDIT_NONE;
                }
            } else {
                selected = GetSelectedEntrantIndex();
                if (selected >= 0 && selected < g_sLiveGameSave.tournamentEntrantCount) {
                    if (g_nTournamentRosterEditAction == TOURNAMENT_ROSTER_EDIT_RENAME_PLAYER) {
                        OpenTextEntryDialog(
                            TOURNAMENT_ROSTER_RENAME_PROMPT,
                            SAVE_NAME_CHARACTERS,
                            (u8 *)g_sLiveGameSave.customRacers[selected].identity.name,
                            0,
                            RefreshTournamentRosterMenuSelection,
                            0,
                            0);
                    } else {
                        removed = g_sLiveGameSave.customRacers[selected];
                        for (index = selected; index < g_sLiveGameSave.tournamentEntrantCount - 1;
                             index++) {
                            g_sLiveGameSave.customRacers[index] =
                                g_sLiveGameSave.customRacers[index + 1];
                        }
                        g_sLiveGameSave.customRacers[index] = removed;
                        g_sLiveGameSave.tournamentEntrantCount--;
                        if (g_sLiveGameSave.tournamentEntrantCount > 0) {
                            if (g_nTournamentRosterEditAction ==
                                TOURNAMENT_ROSTER_EDIT_DELETE_PLAYER) {
                                SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries,
                                                       TOURNAMENT_ROSTER_ENTRY_DELETE_PLAYER);
                            } else {
                                SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries,
                                                       TOURNAMENT_ROSTER_ENTRY_RENAME_PLAYER);
                            }
                        } else {
                            SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries,
                                                   TOURNAMENT_ROSTER_ENTRY_ADD_PLAYER);
                        }
                        g_nTournamentRosterEditAction = TOURNAMENT_ROSTER_EDIT_NONE;
                    }
                }
            }
        }
    }

    if (g_nTournamentRosterEditAction == TOURNAMENT_ROSTER_EDIT_NONE) {
        g_nTournamentRosterMainVisibility =
            TOURNAMENT_ROSTER_VISIBILITY_FULL - g_nTournamentRosterMainVisibility <
                    TOURNAMENT_ROSTER_VISIBILITY_STEP ?
                TOURNAMENT_ROSTER_VISIBILITY_FULL :
                g_nTournamentRosterMainVisibility + TOURNAMENT_ROSTER_VISIBILITY_STEP;
        g_nTournamentRosterListVisibility =
            g_nTournamentRosterListVisibility < TOURNAMENT_ROSTER_VISIBILITY_STEP ?
                0 :
                g_nTournamentRosterListVisibility - TOURNAMENT_ROSTER_VISIBILITY_STEP;
    } else {
        g_nTournamentRosterMainVisibility =
            g_nTournamentRosterMainVisibility < TOURNAMENT_ROSTER_VISIBILITY_STEP ?
                0 :
                g_nTournamentRosterMainVisibility - TOURNAMENT_ROSTER_VISIBILITY_STEP;
        g_nTournamentRosterListVisibility =
            TOURNAMENT_ROSTER_VISIBILITY_FULL - g_nTournamentRosterListVisibility <
                    TOURNAMENT_ROSTER_VISIBILITY_STEP ?
                TOURNAMENT_ROSTER_VISIBILITY_FULL :
                g_nTournamentRosterListVisibility + TOURNAMENT_ROSTER_VISIBILITY_STEP;
    }
    AdvanceProceduralMenuPatterns();
    SkipTournamentBackgroundUpdate();
}
