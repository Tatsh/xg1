#ifndef XG1_N64_RESULTSINIT_H
#define XG1_N64_RESULTSINIT_H

#include "common/memory.h"
#include "n64/frontend/cheatlabel.h"
#include "n64/frontend/menu.h"
#include "n64/pak/controllerpak.h"
#include "n64/race/racerai.h"
#include "n64/race/racermodel.h"
#include "n64/results/finishranking.h"
#include "n64/results/postraceresults.h"
#include "n64/results/resultscascade.h"
#include "n64/save/gamesavestate.h"
#include "n64/save/laprecords.h"
#include "n64/tournament/tournamentbracket.h"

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

/** @ghidraAddress USA: 0x801687c0 */
extern ResultsDriverProfilePrefixCandidate *g_adActiveRaceEntrantProfiles[];
/** @ghidraAddress USA: 0x801687e0 */
extern s32 g_anLiveRaceGridSlotMap[];
/** @ghidraAddress USA: 0x80167c2c */
extern s32 g_nRaceProgressionStageIndex;
/**
 * Live second-series, third-series, and secret-racer unlocks, followed by the secret-racer level.
 * Shares storage with GameSaveRuntimeCandidate::unlocks. Password decoding replaces all four
 * words; progression completion can raise individual flags and the level from zero through three.
 * @ghidraAddress USA: 0x80167c08
 */
extern RaceProgressionUnlockCandidate g_adRaceProgressionUnlocks;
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
/** @ghidraAddress USA: 0x8010b898 */
extern u32 g_adTextEntryScreenDescriptor[5];
/** @ghidraAddress USA: 0x8017aabc */
extern s32 g_nPostRaceProgressionPortrait;
/** @ghidraAddress USA: 0x8017aac4 */
extern s32 g_nPostRaceUnlockTextId;
/** @ghidraAddress USA: 0x8017aac8 */
extern s32 g_nPostRaceUnlockKind;
/** @ghidraAddress USA: 0x8017aacc */
extern s32 g_nPostRaceUnlockItem;
/** @ghidraAddress USA: 0x8017ab30 */
extern s32 g_nPostRaceResultsAnimationPhase;
/** @ghidraAddress USA: 0x8017ab34 */
extern s32 g_nPostRacePendingMenuChoice;
/** @ghidraAddress USA: 0x8017ab54 */
extern s32 g_nPostRacePendingSaveRequest;
/** @ghidraAddress USA: 0x8017ab38 */
extern s32 g_nPostRaceExitConfirmationActive;
/** @ghidraAddress USA: 0x8017ab60 */
extern s32 g_anPostRaceRumblePakPresent[4];
/** @ghidraAddress USA: 0x8016aa00 */
extern s32 g_nPauseMenuSelectionSmoothed;
/** @ghidraAddress USA: 0x801771b4 */
extern s32 g_nPauseMenuSelection;
/** @ghidraAddress USA: 0x8016a570 */
extern s32 g_nPauseConfirmationSelectionSmoothed;
/** @ghidraAddress USA: 0x80175640 */
extern s32 g_nPauseConfirmationSelection;

/** Insert a new single-racer high score and open its name-entry prompt.
 * Skip insertion when random refill is enabled or the score does not exceed the third
 * saved record. Shift lower-ranked records, copy the driver's current name, and prompt
 * for the inserted record's name.
 * @pre The selected track, first result, driver profile, and name storage are valid.
 * Saved score records are sorted in descending order; the copied name fits the record.
 * @ghidraAddress USA: 0x800e8604
 */
void InsertRaceHighScoreAndPromptName(void);
/** Decimal score format for the wide high-score name-entry prompt.
 * @ghidraAddress USA: 0x8009e6a0
 */
extern const char g_szResultsScoreFormat[];
/** Select the progression-stage table for race modes six through eight.
 * @param mode Race mode selected for the current progression.
 * @return The corresponding stage table, or null for other modes.
 * @ghidraAddress USA: 0x800660b8
 */
RaceProgressionStageCandidate *GetRaceModeConfigurationTable(u32 mode);
/** Check whether the current race mode has another stage or tournament match.
 * Ordinary single and multiplayer modes report true. Progression modes inspect the
 * next table record's track index; tournament mode compares the current stage with
 * the final match index.
 * @return Nonzero when another race is available, otherwise zero.
 * @pre The current progression stage indexes a table record with a following sentinel.
 * @ghidraAddress USA: 0x80069080
 */
s32 HasRemainingRaceProgression(void);

/**
 * Rank the finishers, apply progression rewards and initialise the results menu.
 * @param context Menu context passed to the selection callbacks.
 * @pre The race records and entrant profiles describe the completed race.
 * @ghidraAddress USA: 0x800e87bc
 */
void InitializePostRaceResultsScreen(void *context);

#endif
