#include "n64/drafts/resultsinit.h"

#include "n64/progresspassword.h"

void InitializePostRaceResultsScreen(void *context) {
    PostRaceResultCandidate temporary;
    PostRaceResultCandidate *pointer;
    RaceProgressionStageCandidate *stages;
    s32 index;
    s32 place;
    s32 comparison;
    s32 sorted;
    s32 cheatCount;
    s32 spacing;
    s32 music;

    RankRacersByProjectedFinishTime();
    SaveHeapCheckpoint();
    g_nPostRaceResultCount = g_nFinishRecordCount;
    g_wPostRaceResultsRowsHandle =
        AllocateMovableResourceHandle(g_nFinishRecordCount * sizeof(PostRaceResultCandidate));
    g_pPostRaceResults = GetResourceHandlePointer(g_wPostRaceResultsRowsHandle);
    g_wResultsResourceHandle = LoadResourceWithMovableHandle(POST_RACE_RESULTS_RESOURCE);
    g_nPostRaceProgressionPortrait = -1;
    g_nPostRaceProgressionResult = -1;
    g_nPostRaceTargetPoints = -1;
    g_nPostRaceMaxRowStyle = 1;
    g_nPostRaceUnlockTextId = 0;
    g_nPostRaceUnlockKind = 0;
    g_nPostRaceUnlockItem = 0;
    g_nPostRaceLapTimesViewed = 0;
    g_nPostRacePointsViewed = 0;
    g_nPostRaceCanContinue = 1;
    g_nPostRaceResultsAnimationPhase = 1;
    for (index = 0; index < g_nPostRaceResultCount; index++) {
        g_pPostRaceResults[index].racerIndex = g_adRaceFinishRecords[index].racerIndex;
        g_pPostRaceResults[index].profile =
            g_adActiveRaceEntrantProfiles[g_pPostRaceResults[index].racerIndex];
        g_pPostRaceResults[index].racer =
            &g_adRacerPhysicsStates[g_pPostRaceResults[index].racerIndex];
        g_pPostRaceResults[index].finishTicks = g_adRaceFinishRecords[index].tick;
        g_pPostRaceResults[index].initialPlace = index;
        g_pPostRaceResults[index].highlightedLapIndex = -1;
        g_pPostRaceResults[index].awardedPoints =
            g_pPostRaceResults[index].racer->score + (index == 0 ? 8 : 7 - index);
        g_pPostRaceResults[index].animatedAwardedPoints = g_pPostRaceResults[index].awardedPoints;
        if (index > 0 && g_pPostRaceResults[index].finishTicks >= 0 &&
            g_pPostRaceResults[index].finishTicks <= g_pPostRaceResults[index - 1].finishTicks) {
            g_pPostRaceResults[index].finishTicks = g_pPostRaceResults[index - 1].finishTicks + 1;
        }
        if (g_pPostRaceResults[index].finishTicks > 35999) {
            g_pPostRaceResults[index].finishTicks = 35999;
        }
        for (comparison = 0; comparison < 3; comparison++) {
            if (g_pPostRaceResults[index].racer->lapTicks[comparison] > 35999) {
                g_pPostRaceResults[index].racer->lapTicks[comparison] = 35999;
            }
        }
        g_pPostRaceResults[index].gapTicks =
            g_pPostRaceResults[index].finishTicks - g_pPostRaceResults[0].finishTicks;
        g_adRankedPostRaceResults[index] = &g_pPostRaceResults[index];
    }
    switch (g_sPhysicsRaceConfiguration.mode) {
    case 6:
    case 7:
    case 8:
        g_nPostRacePasswordVisible = 1;
        UpdatePostRaceLapRecords(1);
        for (index = 0; index < g_nPostRaceResultCount; index++) {
            g_anLiveRaceGridSlotMap[index] = g_pPostRaceResults[index].racerIndex;
            if (g_pPostRaceResults[index].profile->humanControlled && index < 7) {
                if (!(g_pPostRaceResults[index].racer->raceEventFlags & 1)) {
                    g_pPostRaceResults[index].awardedPoints++;
                }
                if (g_adRaceProgressionUnlocks.secondSeriesUnlocked) {
                    if (!(g_pPostRaceResults[index].racer->raceEventFlags & 2)) {
                        g_pPostRaceResults[index].awardedPoints++;
                    }
                    if (!(g_pPostRaceResults[index].racer->raceEventFlags & 16)) {
                        g_pPostRaceResults[index].awardedPoints++;
                    }
                }
                if (!(g_pPostRaceResults[index].racer->raceEventFlags & 4)) {
                    g_pPostRaceResults[index].awardedPoints++;
                }
                if (index < 3 && (g_pPostRaceResults[index].racer->raceEventFlags & 96) == 96) {
                    g_pPostRaceResults[index].awardedPoints++;
                }
                if (index == 0 && g_pPostRaceResults[0].racer->overtakeCount >= 25) {
                    g_pPostRaceResults[0].awardedPoints++;
                }
            }
            g_pPostRaceResults[index].profile->points += g_pPostRaceResults[index].awardedPoints;
            g_pPostRaceResults[index].profile->finishPlaceCounts[index]++;
        }
        do {
            sorted = 1;
            for (index = 0; index < g_nPostRaceResultCount - 1; index++) {
                if (g_adRankedPostRaceResults[index]->profile->points <
                    g_adRankedPostRaceResults[index + 1]->profile->points) {
                    comparison = 1;
                } else if (g_adRankedPostRaceResults[index + 1]->profile->points <
                           g_adRankedPostRaceResults[index]->profile->points) {
                    comparison = -1;
                } else {
                    comparison = 0;
                    for (place = 0; place < 8; place++) {
                        if (g_adRankedPostRaceResults[index]->profile->finishPlaceCounts[place] <
                            g_adRankedPostRaceResults[index + 1]
                                ->profile->finishPlaceCounts[place]) {
                            comparison = 1;
                            break;
                        }
                        if (g_adRankedPostRaceResults[index + 1]
                                ->profile->finishPlaceCounts[place] <
                            g_adRankedPostRaceResults[index]->profile->finishPlaceCounts[place]) {
                            comparison = -1;
                            break;
                        }
                    }
                    if (!comparison) {
                        comparison = g_adRankedPostRaceResults[index + 1]->initialPlace <
                                             g_adRankedPostRaceResults[index]->initialPlace ?
                                         1 :
                                         -1;
                    }
                }
                if (comparison > 0) {
                    pointer = g_adRankedPostRaceResults[index];
                    g_adRankedPostRaceResults[index] = g_adRankedPostRaceResults[index + 1];
                    g_adRankedPostRaceResults[index + 1] = pointer;
                    sorted = 0;
                }
            }
        } while (!sorted);
        stages = GetRaceModeConfigurationTable(g_sPhysicsRaceConfiguration.mode);
        if (stages[g_nRaceProgressionStageIndex + 1].trackIndex >= 0) {
            g_nPostRaceTargetPoints = stages[g_nRaceProgressionStageIndex].targetPoints;
            g_nPostRaceCanContinue = 0;
            for (index = 0; index < g_nPostRaceResultCount; index++) {
                if (g_pPostRaceResults[index].profile->humanControlled) {
                    g_nPostRaceProgressionPortrait =
                        g_pPostRaceResults[index].profile->vehicleIndex;
                    if (g_pPostRaceResults[index].profile->points >= g_nPostRaceTargetPoints) {
                        g_nPostRaceCanContinue = 1;
                        break;
                    }
                }
            }
            if (g_nPostRaceCanContinue) {
                g_nPostRaceProgressionPortrait = -1;
            } else {
                g_nPostRaceProgressionResult = 0;
            }
        } else {
            g_nPostRaceCanContinue = 0;
            for (index = 0; index < 3; index++) {
                if (g_adRankedPostRaceResults[index]->profile->humanControlled) {
                    if (g_adRankedPostRaceResults[index]->profile->vehicleIndex >= 8) {
                        g_nPostRaceUnlockTextId = 204;
                        g_nPostRaceUnlockKind = 4;
                        for (cheatCount = 0; g_adCheatCodeNames[cheatCount]; cheatCount++) {
                        }
                        g_nPostRaceUnlockItem =
                            g_nMenuWorkerFrameCounter %
                                (g_adRaceProgressionUnlocks.secretRacerLevel >= 3 ?
                                     cheatCount - 6 :
                                     cheatCount - 8) +
                            2;
                    } else {
                        if (g_sPhysicsRaceConfiguration.mode == 6) {
                            g_adRaceProgressionUnlocks.secondSeriesUnlocked = 1;
                            g_nPostRaceUnlockTextId = 198;
                            g_nPostRaceUnlockKind = 4;
                            g_nPostRaceUnlockItem = 0;
                        } else if (g_sPhysicsRaceConfiguration.mode == 7) {
                            g_adRaceProgressionUnlocks.thirdSeriesUnlocked = 1;
                            g_nPostRaceUnlockTextId = 201;
                            g_nPostRaceUnlockKind = 4;
                            g_nPostRaceUnlockItem = 1;
                        } else if (g_sPhysicsRaceConfiguration.mode == 8) {
                            if (!g_adRaceProgressionUnlocks.secretRacerUnlocked) {
                                g_adRaceProgressionUnlocks.secretRacerUnlocked = 1;
                                g_nPostRaceUnlockKind = 1;
                            }
                            if (g_nRaceDifficulty >= 2) {
                                if (index == 0) {
                                    if (g_adRankedPostRaceResults[0]
                                            ->profile->finishPlaceCounts[0] >= 12) {
                                        if (g_adRaceProgressionUnlocks.secretRacerLevel < 3) {
                                            g_adRaceProgressionUnlocks.secretRacerLevel = 3;
                                            g_nPostRaceUnlockKind = 3;
                                        }
                                    } else if (g_adRaceProgressionUnlocks.secretRacerLevel < 3) {
                                        if (g_adRaceProgressionUnlocks.secretRacerLevel < 2) {
                                            g_adRaceProgressionUnlocks.secretRacerLevel = 2;
                                            g_nPostRaceUnlockKind = 2;
                                        }
                                        g_nPostRaceUnlockTextId = 200;
                                    }
                                }
                            } else {
                                if (g_adRaceProgressionUnlocks.secretRacerLevel <
                                    g_nRaceDifficulty) {
                                    g_adRaceProgressionUnlocks.secretRacerLevel = g_nRaceDifficulty;
                                }
                                g_nPostRaceUnlockTextId = 199;
                            }
                            if (!g_nPostRaceUnlockKind) {
                                g_nPostRaceUnlockKind = 4;
                                for (cheatCount = 0; g_adCheatCodeNames[cheatCount]; cheatCount++) {
                                }
                                g_nPostRaceUnlockItem =
                                    g_nMenuWorkerFrameCounter %
                                        (g_adRaceProgressionUnlocks.secretRacerLevel >= 3 ?
                                             cheatCount - 6 :
                                             cheatCount - 8) +
                                    2;
                            }
                        }
                    }
                    g_nPostRaceProgressionPortrait =
                        g_adRankedPostRaceResults[index]->profile->vehicleIndex;
                    g_nPostRaceProgressionResult = index == 0 ? 2 : 1;
                    break;
                }
            }
        }
        g_nPostRaceMaxRowStyle = 2;
        g_nPostRaceResultsAnimationPhase = 0;
        break;
    case 9:
        if (g_nTournamentRaceType >= 3) {
            if (g_nPauseFrontendTransitionRequested) {
                if (g_pPostRaceResults[0].profile->controllerIndex == g_nPauseOwnerRacerIndex) {
                    temporary = g_pPostRaceResults[0];
                    g_pPostRaceResults[0] = g_pPostRaceResults[1];
                    g_pPostRaceResults[1] = temporary;
                }
                g_pPostRaceResults[0].racerIndex = 0;
                g_pPostRaceResults[0].finishTicks = -1;
                g_pPostRaceResults[0].gapTicks = 0;
                g_pPostRaceResults[0].awardedPoints = 0;
                g_pPostRaceResults[0].initialPlace = 0;
                g_pPostRaceResults[0].highlightedLapIndex = -1;
                g_pPostRaceResults[1].racerIndex = 1;
                g_pPostRaceResults[1].finishTicks = 0;
                g_pPostRaceResults[1].gapTicks = 0;
                g_pPostRaceResults[1].awardedPoints = 0;
                g_pPostRaceResults[1].initialPlace = 1;
                g_pPostRaceResults[1].highlightedLapIndex = -1;
                g_pPostRaceResults[1].profile->resultRating = 4;
            } else {
                do {
                    sorted = 1;
                    for (index = 0; index < g_nPostRaceResultCount - 1; index++) {
                        if (g_pPostRaceResults[index].finishTicks < 0) {
                            comparison = -1;
                        } else if (g_pPostRaceResults[index + 1].finishTicks < 0) {
                            comparison = 1;
                        } else {
                            comparison = g_pPostRaceResults[index].finishTicks <
                                                 g_pPostRaceResults[index + 1].finishTicks ?
                                             1 :
                                             -1;
                        }
                        if (comparison > 0) {
                            temporary = g_pPostRaceResults[index];
                            g_pPostRaceResults[index] = g_pPostRaceResults[index + 1];
                            g_pPostRaceResults[index + 1] = temporary;
                            sorted = 0;
                        }
                    }
                } while (!sorted);
                if (g_pPostRaceResults[0].racer->health < 15.0f) {
                    g_pPostRaceResults[1].profile->resultRating = 1;
                } else if (g_pPostRaceResults[0].racer->health < 33.0f) {
                    g_pPostRaceResults[1].profile->resultRating = 2;
                } else if (g_pPostRaceResults[0].racer->health < 66.0f) {
                    g_pPostRaceResults[1].profile->resultRating = 3;
                } else {
                    g_pPostRaceResults[1].profile->resultRating = 4;
                }
            }
            g_nPostRaceMaxRowStyle = 0;
        } else {
            if (g_nPauseFrontendTransitionRequested) {
                if (g_pPostRaceResults[0].profile->controllerIndex == g_nPauseOwnerRacerIndex) {
                    temporary = g_pPostRaceResults[0];
                    g_pPostRaceResults[0] = g_pPostRaceResults[1];
                    g_pPostRaceResults[1] = temporary;
                }
                g_pPostRaceResults[0].racerIndex = 0;
                g_pPostRaceResults[0].finishTicks = 0;
                g_pPostRaceResults[0].gapTicks = 0;
                g_pPostRaceResults[0].awardedPoints = 0;
                g_pPostRaceResults[0].initialPlace = 0;
                g_pPostRaceResults[0].highlightedLapIndex = -1;
                g_pPostRaceResults[0].racer->lapTicks[0] = -1;
                g_pPostRaceResults[0].racer->lapTicks[1] = -1;
                g_pPostRaceResults[0].racer->lapTicks[2] = -1;
                g_pPostRaceResults[1].racerIndex = 1;
                g_pPostRaceResults[1].finishTicks = -1;
                g_pPostRaceResults[1].gapTicks = 0;
                g_pPostRaceResults[1].awardedPoints = 0;
                g_pPostRaceResults[1].initialPlace = 1;
                g_pPostRaceResults[1].highlightedLapIndex = -1;
                g_pPostRaceResults[1].racer->lapTicks[0] = -1;
                g_pPostRaceResults[1].racer->lapTicks[1] = -1;
                g_pPostRaceResults[1].racer->lapTicks[2] = -1;
                g_pPostRaceResults[1].profile->resultRating = 4;
            } else {
                UpdatePostRaceLapRecords(0);
                if (g_pPostRaceResults[1].gapTicks < 120) {
                    g_pPostRaceResults[1].profile->resultRating = 1;
                } else if (g_pPostRaceResults[1].gapTicks < 240) {
                    g_pPostRaceResults[1].profile->resultRating = 2;
                } else if (g_pPostRaceResults[1].gapTicks < 600) {
                    g_pPostRaceResults[1].profile->resultRating = 3;
                } else {
                    g_pPostRaceResults[1].profile->resultRating = 4;
                }
            }
        }
        g_nPostRacePasswordVisible = 0;
        g_nPostRaceResultsAnimationPhase = 0;
        g_pPostRaceResults[1].profile->points = g_nTournamentStageIndex;
        break;
    case 2:
        g_pPostRaceResults[0].racerIndex = 0;
        g_nPostRaceResultCount = 1;
        g_pPostRaceResults[0].racer = &g_adRacerPhysicsStates[0];
        g_pPostRaceResults[0].finishTicks = 0;
        g_pPostRaceResults[0].gapTicks = 0;
        g_pPostRaceResults[0].initialPlace = 0;
        g_pPostRaceResults[0].highlightedLapIndex = -1;
        g_pPostRaceResults[0].awardedPoints = 0;
        g_pPostRaceResults[0].profile = g_adActiveRaceEntrantProfiles[0];
        InsertRaceHighScoreAndPromptName();
        g_nPostRacePasswordVisible = 0;
        g_nPostRaceMaxRowStyle = 0;
        break;
    case 1:
        UpdatePostRaceLapRecords(1);
        g_nPostRacePasswordVisible = 0;
        break;
    case 4:
        g_nPostRacePasswordVisible = 0;
        do {
            sorted = 1;
            for (index = 0; index < g_nPostRaceResultCount - 1; index++) {
                if (g_pPostRaceResults[index].racer->score <
                    g_pPostRaceResults[index + 1].racer->score) {
                    comparison = 1;
                } else if (g_pPostRaceResults[index + 1].racer->score <
                           g_pPostRaceResults[index].racer->score) {
                    comparison = -1;
                } else {
                    comparison = g_pPostRaceResults[index + 1].initialPlace <
                                         g_pPostRaceResults[index].initialPlace ?
                                     1 :
                                     -1;
                }
                if (comparison > 0) {
                    temporary = g_pPostRaceResults[index];
                    g_pPostRaceResults[index] = g_pPostRaceResults[index + 1];
                    g_pPostRaceResults[index + 1] = temporary;
                    sorted = 0;
                }
            }
        } while (!sorted);
        g_nPostRaceMaxRowStyle = 0;
        break;
    case 5:
        g_nPostRacePasswordVisible = 0;
        do {
            sorted = 1;
            for (index = 0; index < g_nPostRaceResultCount - 1; index++) {
                if (g_pPostRaceResults[index].finishTicks < 0) {
                    comparison = -1;
                } else if (g_pPostRaceResults[index + 1].finishTicks < 0) {
                    comparison = 1;
                } else {
                    comparison = g_pPostRaceResults[index].finishTicks <
                                         g_pPostRaceResults[index + 1].finishTicks ?
                                     1 :
                                     -1;
                }
                if (comparison > 0) {
                    temporary = g_pPostRaceResults[index];
                    g_pPostRaceResults[index] = g_pPostRaceResults[index + 1];
                    g_pPostRaceResults[index + 1] = temporary;
                    sorted = 0;
                }
            }
        } while (!sorted);
        if (g_pPostRaceResults[0].finishTicks < 0 && g_pPostRaceResults[1].finishTicks >= 0) {
            g_pPostRaceResults[0].profile->points++;
        }
        do {
            sorted = 1;
            for (index = 0; index < g_nPostRaceResultCount - 1; index++) {
                if (g_adRankedPostRaceResults[index]->profile->points <
                    g_adRankedPostRaceResults[index + 1]->profile->points) {
                    comparison = 1;
                } else if (g_adRankedPostRaceResults[index + 1]->profile->points <
                           g_adRankedPostRaceResults[index]->profile->points) {
                    comparison = -1;
                } else if (g_adRankedPostRaceResults[index]->finishTicks < 0) {
                    comparison = -1;
                } else if (g_adRankedPostRaceResults[index + 1]->finishTicks < 0) {
                    comparison = 1;
                } else {
                    comparison = g_adRankedPostRaceResults[index]->finishTicks <
                                         g_adRankedPostRaceResults[index + 1]->finishTicks ?
                                     1 :
                                     -1;
                }
                if (comparison > 0) {
                    pointer = g_adRankedPostRaceResults[index];
                    g_adRankedPostRaceResults[index] = g_adRankedPostRaceResults[index + 1];
                    g_adRankedPostRaceResults[index + 1] = pointer;
                    sorted = 0;
                }
            }
        } while (!sorted);
        g_nPostRaceMaxRowStyle = 1;
        g_nPostRaceResultsAnimationPhase = 0;
        break;
    default:
        UpdatePostRaceLapRecords(0);
        g_nPostRacePasswordVisible = 0;
        break;
    }
    EncodeProgressUnlockPassword(g_szProgressPasswordEntryBuffer);
    spacing = 16;
    if (GetMenuLocalizationIdentifier() == MENU_LOCALIZATION_GERMAN) {
        spacing = 12;
    }
    SetFontPixelHeight(16);
    g_adPostRaceResultsMenuEntries[1].x =
        300 - CalculateFontTextWidth(
                  ResolveLocalizedMenuText(g_adPostRaceResultsMenuEntries[1].content.textId));
    g_adPostRaceResultsMenuEntries[0].x = g_adPostRaceResultsMenuEntries[1].x -
                                          CalculateFontTextWidth(ResolveLocalizedMenuText(
                                              g_adPostRaceResultsMenuEntries[0].content.textId)) -
                                          spacing;
    g_adPostRaceResultsMenuEntries[2].x = g_adPostRaceResultsMenuEntries[0].x -
                                          CalculateFontTextWidth(ResolveLocalizedMenuText(
                                              g_adPostRaceResultsMenuEntries[2].content.textId)) -
                                          spacing;
    InitializeMenuSelectionCallbacks(g_adPostRaceResultsMenuEntries, context);
    if (!HasRemainingRaceProgression()) {
        g_nPostRaceCanContinue = 0;
    }
    if (g_nPostRaceCanContinue) {
        g_adPostRaceResultsMenuEntries[0].flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
        g_adPostRaceResultsMenuEntries[1].flags &= ~MENU_ENTRY_HIDDEN;
        if ((u32)g_sPhysicsRaceConfiguration.mode < 2 ||
            (u32)(g_sPhysicsRaceConfiguration.mode - 2) < 2 ||
            (u32)(g_sPhysicsRaceConfiguration.mode - 4) < 2) {
            g_adPostRaceResultsMenuEntries[2].flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
        } else {
            g_adPostRaceResultsMenuEntries[2].flags |= MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN;
        }
        SelectMenuEntryByIndex(g_adPostRaceResultsMenuEntries, 0);
    } else {
        g_adPostRaceResultsMenuEntries[0].flags |= MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN;
        g_adPostRaceResultsMenuEntries[1].flags |= MENU_ENTRY_HIDDEN;
        g_adPostRaceResultsMenuEntries[2].flags |= MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN;
        SelectMenuEntryByIndex(g_adPostRaceResultsMenuEntries, 1);
    }
    LoadMenuSceneAnimation(POST_RACE_SCENE_RESOURCE);
    if (g_nPostRaceCanContinue) {
        switch (g_sPhysicsRaceConfiguration.mode) {
        case 6:
            g_nPostRaceTournamentSavePending = 0;
            g_nPostRacePendingSaveRequest = g_nPostRaceSessionSavePending =
                g_nRaceProgressionStageIndex == 1;
            break;
        case 7:
            g_nPostRaceTournamentSavePending = 0;
            g_nPostRacePendingSaveRequest = g_nPostRaceSessionSavePending =
                g_nRaceProgressionStageIndex == 3;
            break;
        case 8:
            g_nPostRacePendingSaveRequest = g_nPostRaceSessionSavePending =
                g_nRaceProgressionStageIndex == 2 || g_nRaceProgressionStageIndex == 5 ||
                g_nRaceProgressionStageIndex == 8;
            g_nPostRaceTournamentSavePending = 0;
            break;
        case 9:
            g_nPostRaceSessionSavePending = 0;
            g_nPostRaceTournamentSavePending = 1;
            g_nPostRacePendingSaveRequest = g_nTournamentResumeFlag == 0;
            break;
        default:
            g_nPostRaceSessionSavePending = 0;
            g_nPostRaceTournamentSavePending = 0;
            g_nPostRacePendingSaveRequest = 0;
            break;
        }
    } else {
        g_nPostRaceSessionSavePending = 0;
        g_nPostRaceTournamentSavePending = 0;
        g_nPostRacePendingSaveRequest = 0;
    }
    g_nPostRaceProgressSavePending =
        g_nPostRaceProgressionResult > 0 && g_sPhysicsRaceConfiguration.mode != 9;
    for (index = 0; index < CONTROLLER_PORT_COUNT; index++) {
        g_anPostRaceRumblePakPresent[index] =
            g_anControllerAccessoryTypes[index] == CONTROLLER_RUMBLE_PAK_READY;
    }
    if (IsMenuScreenPresent(g_adTextEntryScreenDescriptor)) {
        g_nRaceResultsSavePromptStage = 0;
    } else if (FindUsableControllerPakPort() >= 0) {
        g_nRaceResultsSavePromptStage = 2;
    } else if (g_nControllerPakFoundThisScan || g_nPostRaceSessionSavePending ||
               g_nPostRaceTournamentSavePending || g_nPostRaceProgressSavePending) {
        g_nRaceResultsSavePromptStage = 1;
    } else {
        g_nRaceResultsSavePromptStage = 10;
    }
    if (g_nPostRaceResultCount < 5 && g_pPostRaceResults[0].profile->humanControlled) {
        g_pPostRaceResultsModel =
            LoadPrimaryRacerModel_8004E380(g_pPostRaceResults[0].profile->vehicleIndex);
    } else {
        g_pPostRaceResultsModel = 0;
    }
    g_wPostRaceResultsSpriteHandle = LoadResourceWithMovableHandle(POST_RACE_SPRITES_RESOURCE);
    g_nPostRacePointsNextTick = -1;
    g_nPostRaceLapHighlightStartTick = -1;
    g_nPostRaceSpriteOpacity = 0;
    g_nPostRaceMenuOpacity = 0;
    g_nPostRaceResultsTick = 0;
    g_nPostRaceExitConfirmationActive = 0;
    g_nPauseTransitionOpacity = 0;
    g_nPauseMenuSelectionSmoothed = 255;
    g_nPauseMenuSelection = 255;
    g_nPauseConfirmationSelectionSmoothed = 255;
    g_nPauseConfirmationSelection = 255;
    for (index = 0; index < 8; index++) {
        g_adPostRaceResultRowStyles[index] = 0;
        g_anPostRaceTargetRowStyles[index] = 0;
        g_anPostRaceRowFlipAngles[index] = 0;
    }
    if (g_nPostRaceProgressionPortrait >= 0 && g_nPostRaceProgressionResult > 0) {
        music = 14;
    } else if (g_sPhysicsRaceConfiguration.mode == 9 &&
               g_nTournamentStageIndex >= g_nTournamentEntrantCount - 2) {
        music = 14;
    } else {
        music = 13;
    }
    RequestMusicTrack(music);
    g_nPostRacePendingMenuChoice = -1;
}
