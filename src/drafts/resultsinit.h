#ifndef XG1_RESULTSINIT_DRAFT_H
#define XG1_RESULTSINIT_DRAFT_H

#include "controllerpak.h"
#include "memory.h"
#include "menu.h"
#include "postraceresults.h"
#include "racerai.h"
#include "racermodel.h"
#include "tournamentbracket.h"

enum {
    POST_RACE_RESULTS_RESOURCE = 26,
    POST_RACE_SPRITES_RESOURCE = 29,
    POST_RACE_SCENE_RESOURCE = 19
};

typedef struct {
    s32 trackIndex;
    s32 targetPoints;
    f32 accelerationScale;
} RaceProgressionStageCandidate;

typedef struct {
    s32 secondSeriesUnlocked;
    s32 thirdSeriesUnlocked;
    s32 secretRacerUnlocked;
    s32 secretRacerLevel;
} RaceProgressionUnlockCandidate;

/** @ghidraAddress USA: 0x801687c0 */
extern ResultsDriverProfilePrefixCandidate *g_adActiveRaceEntrantProfiles[];
/** @ghidraAddress USA: 0x801687e0 */
extern s32 g_anLiveRaceGridSlotMap[];
/** @ghidraAddress USA: 0x80167c2c */
extern s32 g_nRaceProgressionStageIndex;
/** @ghidraAddress USA: 0x80167c08 */
extern RaceProgressionUnlockCandidate g_sRaceProgressionUnlocks;
/** @ghidraAddress USA: 0x801682d4 */
extern s32 g_nTournamentStageIndex;
/** @ghidraAddress USA: 0x801682d8 */
extern s32 g_nTournamentRaceType;
/** @ghidraAddress USA: 0x801682dc */
extern s32 g_nTournamentResumeFlag;
/** @ghidraAddress USA: 0x8016a630 */
extern s32 g_nPauseOwnerRacerIndex;
/** @ghidraAddress USA: 0x8016a634 */
extern s32 g_nPauseFrontendTransitionRequested;
/** @ghidraAddress USA: 0x8010c45c */
extern const char *g_adCheatCodeNames[];
/** @ghidraAddress USA: 0x8010b898 */
extern u32 g_adTextEntryScreenDescriptor[5];
/** @ghidraAddress USA: 0x8016ed34 */
extern s32 g_nControllerPakFoundThisScan;
/** @ghidraAddress USA: 0x8017aabc */
extern s32 g_nPostRaceProgressionPortrait;
/** @ghidraAddress USA: 0x8017aac4 */
extern s32 g_nPostRaceUnlockTextId;
/** @ghidraAddress USA: 0x8017aac8 */
extern s32 g_nPostRaceUnlockKind;
/** @ghidraAddress USA: 0x8017aacc */
extern s32 g_nPostRaceUnlockItem;
/** @ghidraAddress USA: 0x8017ab20 */
extern s16 g_nPostRaceMaxRowStyle;
/** @ghidraAddress USA: 0x8017ab30 */
extern s32 g_nPostRaceResultsAnimationPhase;
/** @ghidraAddress USA: 0x8017ab34 */
extern s32 g_nPostRacePendingMenuChoice;
/** @ghidraAddress USA: 0x8017ab54 */
extern s32 g_nPostRacePendingSaveRequest;
/** @ghidraAddress USA: 0x8017ab24 */
extern s32 g_nPostRaceLapTimesViewed;
/** @ghidraAddress USA: 0x8017ab28 */
extern s32 g_nPostRacePointsViewed;
/** @ghidraAddress USA: 0x8017ab38 */
extern s32 g_nPostRaceExitConfirmationActive;
/** @ghidraAddress USA: 0x8017ab60 */
extern s32 g_anPostRaceRumblePakPresent[4];
/** @ghidraAddress USA: 0x8017ab00 */
extern s16 g_anPostRaceTargetRowStyles[8];
/** @ghidraAddress USA: 0x8016aa00 */
extern s32 g_nPauseMenuSelectionSmoothed;
/** @ghidraAddress USA: 0x801771b4 */
extern s32 g_nPauseMenuSelection;
/** @ghidraAddress USA: 0x8016a570 */
extern s32 g_nPauseConfirmationSelectionSmoothed;
/** @ghidraAddress USA: 0x80175640 */
extern s32 g_nPauseConfirmationSelection;

/** @ghidraAddress USA: 0x800ae5ec */
void RankRacersByProjectedFinishTime(void);
/** @ghidraAddress USA: 0x800e82a0 */
void UpdatePostRaceLapRecords(s32 updateProgress);
/** @ghidraAddress USA: 0x800e8604 */
void InsertRaceHighScoreAndPromptName(void);
/** @ghidraAddress USA: 0x800660b8 */
RaceProgressionStageCandidate *GetRaceModeConfigurationTable(s32 mode);
/** @ghidraAddress USA: 0x800692d0 */
void EncodeProgressUnlockPassword(char *buffer);
/** @ghidraAddress USA: 0x80069080 */
s32 HasRemainingRaceProgression(void);

/**
 * @stub
 * @ghidraAddress USA: 0x800e87bc
 */
void InitializePostRaceResultsScreen(void *context);

#endif
