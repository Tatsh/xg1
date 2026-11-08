#include "n64/drafts/racestage.h"

void AdvanceRaceModeStage(void) {
    s32 leftEntrants[RACE_STAGE_BRANCH_CAPACITY];
    s32 rightEntrants[RACE_STAGE_BRANCH_CAPACITY];
    s32 leftCount;
    s32 rightCount;
    s32 round;
    s32 controller;
    const RaceProgressionStageCandidate *stages;

    switch ((u32)g_sLiveGameSave.selectedRaceMode) {
    case RACE_CONFIGURATION_SINGLE_RACE:
        g_sLiveGameSave.projectedRacerLabelMode = g_sLiveGameSave.bikeLabelDisplayMode;
        PrepareRaceInterfaceTextAndCheats(0);
        break;
    case RACE_CONFIGURATION_SOLO_LAPS:
    case RACE_CONFIGURATION_SOLO_SCORE:
        g_sLiveGameSave.projectedRacerLabelMode = 0;
        PrepareRaceInterfaceTextAndCheats(0);
        break;
    case RACE_CONFIGURATION_MULTIPLAYER_LAPS:
    case RACE_CONFIGURATION_MULTIPLAYER_SCORE:
        g_sLiveGameSave.projectedRacerLabelMode =
            g_sLiveGameSave.raceSetupLocalPlayerCount < RACE_STAGE_LABEL_PLAYER_THRESHOLD ?
                0 :
                g_sLiveGameSave.bikeLabelDisplayMode;
        PrepareRaceInterfaceTextAndCheats(0);
        break;
    case RACE_CONFIGURATION_MULTIPLAYER_LABELS:
        g_sLiveGameSave.projectedRacerLabelMode = 1;
        PrepareRaceInterfaceTextAndCheats(0);
        break;
    case GAME_SAVE_FIRST_PROGRESSION_MODE:
    case GAME_SAVE_SECOND_PROGRESSION_MODE:
    case GAME_SAVE_THIRD_PROGRESSION_MODE:
        if (g_sLiveGameSave.progressionStageIndex < 0) {
            g_sLiveGameSave.raceSetupLocalPlayerCount = 1;
            g_sLiveGameSave.minimumLocalPlayers = 1;
            g_sLiveGameSave.maximumLocalPlayers = RACE_STAGE_CONTROLLER_COUNT;
        } else {
            g_sLiveGameSave.raceSetupLocalPlayerCount = g_sLiveGameSave.progressionPlayerCount;
            g_sLiveGameSave.minimumLocalPlayers = g_sLiveGameSave.progressionPlayerCount;
            g_sLiveGameSave.maximumLocalPlayers = g_sLiveGameSave.progressionPlayerCount;
        }
        switch ((u32)g_sLiveGameSave.selectedRaceMode) {
        default:
            stages = 0;
            break;
        case GAME_SAVE_FIRST_PROGRESSION_MODE:
            stages = g_adFirstProgressionStages;
            break;
        case GAME_SAVE_SECOND_PROGRESSION_MODE:
            stages = g_adSecondProgressionStages;
            break;
        case GAME_SAVE_THIRD_PROGRESSION_MODE:
            stages = g_adThirdProgressionStages;
            break;
        }
        g_sLiveGameSave.progressionStageIndex++;
        g_sLiveGameSave.selectedTrackIndex =
            stages[g_sLiveGameSave.progressionStageIndex].trackIndex;
        g_sLiveGameSave.accelerationRaceScale =
            stages[g_sLiveGameSave.progressionStageIndex].accelerationScale;
        g_sLiveGameSave.tracks[g_sLiveGameSave.selectedTrackIndex].unlocked = 1;
        g_sLiveGameSave.projectedRacerLabelMode = g_sLiveGameSave.bikeLabelDisplayMode;
        if (g_sLiveGameSave.progressionStageIndex == 0) {
            RequestMenuScreenTransition(&g_sVehicleSelectionScreen, 0);
        } else {
            PrepareRaceInterfaceTextAndCheats(0);
        }
        break;
    case GAME_SAVE_TOURNAMENT_MODE:
        g_sLiveGameSave.tournamentStageIndex++;
        ResolveTournamentMatchBranches(g_sLiveGameSave.tournamentEntrantCount,
                                       g_sLiveGameSave.tournamentStageIndex,
                                       0,
                                       &leftCount,
                                       leftEntrants,
                                       0,
                                       &rightCount,
                                       rightEntrants,
                                       &round);
        RemoveEliminatedTournamentEntrants(
            &leftCount, leftEntrants, g_sLiveGameSave.tournamentStageIndex);
        RemoveEliminatedTournamentEntrants(
            &rightCount, rightEntrants, g_sLiveGameSave.tournamentStageIndex);
        g_sLiveGameSave.raceSetupLocalPlayerCount = RACE_STAGE_CONTROLLER_COUNT;
        g_sLiveGameSave.minimumLocalPlayers = RACE_STAGE_CONTROLLER_COUNT;
        g_sLiveGameSave.maximumLocalPlayers = RACE_STAGE_CONTROLLER_COUNT;
        if (g_sLiveGameSave.tournamentRaceType >= RACE_STAGE_TRACKS_PER_ROUND) {
            g_sLiveGameSave.selectedTrackIndex = round + RACE_STAGE_EXTRA_TRACK_BASE;
        } else {
            g_sLiveGameSave.selectedTrackIndex =
                g_sLiveGameSave.tournamentRaceType + round * RACE_STAGE_TRACKS_PER_ROUND;
            if ((u32)(g_sLiveGameSave.selectedTrackIndex - RACE_STAGE_TRACKS_PER_ROUND) <
                RACE_STAGE_TRACKS_PER_ROUND) {
                g_sLiveGameSave.selectedTrackIndex += RACE_STAGE_TRACKS_PER_ROUND;
            } else if ((u32)(g_sLiveGameSave.selectedTrackIndex - 2 * RACE_STAGE_TRACKS_PER_ROUND) <
                       RACE_STAGE_TRACKS_PER_ROUND) {
                g_sLiveGameSave.selectedTrackIndex -= RACE_STAGE_TRACKS_PER_ROUND;
            }
        }
        controller = g_sLiveGameSave.customRacers[rightEntrants[0]].identity.controllerIndex;
        if ((u32)controller >= RACE_STAGE_CONTROLLER_COUNT) {
            controller = RACE_STAGE_SECOND_CONTROLLER;
        }
        g_sLiveGameSave.activeEntrantProfiles[RACE_STAGE_SECOND_CONTROLLER - controller] =
            &g_sLiveGameSave.customRacers[leftEntrants[0]];
        g_sLiveGameSave.activeEntrantProfiles[controller] =
            &g_sLiveGameSave.customRacers[rightEntrants[0]];
        g_sLiveGameSave.activeEntrantProfiles[RACE_STAGE_FIRST_CONTROLLER]
            ->identity.controllerIndex = RACE_STAGE_FIRST_CONTROLLER;
        g_sLiveGameSave.activeEntrantProfiles[RACE_STAGE_SECOND_CONTROLLER]
            ->identity.controllerIndex = RACE_STAGE_SECOND_CONTROLLER;
        g_sLiveGameSave.projectedRacerLabelMode =
            g_sLiveGameSave.tournamentRaceType >= RACE_STAGE_TRACKS_PER_ROUND;
        RequestMenuScreenTransition(&g_sTournamentBracketScreen, 0);
        break;
    }
}
