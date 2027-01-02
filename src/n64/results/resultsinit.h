#ifndef XG1_N64_RESULTSINIT_H
#define XG1_N64_RESULTSINIT_H

/**
 * @file
 * Initialisation of the post-race results screen: ranking, championship points, progression
 * and unlock rewards, save requests, and the shared pause and tournament state it reads.
 */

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

/** Resource identifiers loaded by the results screen. */
enum {
    POST_RACE_RESULTS_RESOURCE = 26, /*!< Results resource loaded with a movable handle. */
    POST_RACE_SPRITES_RESOURCE = 29, /*!< Sprite resource of the results rows. */
    POST_RACE_SCENE_RESOURCE = 19    /*!< Background scene animation of the results screen. */
};

/** One stage record of a progression table, terminated by a negative track index. */
typedef struct {
    s32 trackIndex;        /*!< Track of the stage, or negative after the final stage. */
    s32 targetPoints;      /*!< Championship points a human entrant needs to continue. */
    f32 accelerationScale; /*!< Acceleration scale copied into the live save for the stage. */
} RaceProgressionStageCandidate;

/**
 * Entrant profile of each racer, indexed by racer.
 *
 * @ghidraAddress USA: 0x801687c0
 */
extern ResultsDriverProfilePrefixCandidate *g_adActiveRaceEntrantProfiles[];
/**
 * Racer index of each starting-grid slot, read when the track places its racers.
 *
 * @ghidraAddress USA: 0x801687e0
 */
extern s32 g_anLiveRaceGridSlotMap[];
/**
 * Index of the current stage in the progression table of the selected race mode.
 *
 * @ghidraAddress USA: 0x80167c2c
 */
extern s32 g_nRaceProgressionStageIndex;
/**
 * Live second-series, third-series, and secret-racer unlocks, followed by the secret-racer level.
 * Shares storage with GameSaveRuntimeCandidate::unlocks. Password decoding replaces all four
 * words; progression completion can raise individual flags and the level from zero through three.
 * @ghidraAddress USA: 0x80167c08
 */
extern RaceProgressionUnlockCandidate g_adRaceProgressionUnlocks;
/**
 * Index of the current tournament match, reset to -1 when the roster opens.
 *
 * @ghidraAddress USA: 0x801682d4
 */
extern s32 g_nTournamentStageIndex;
/**
 * Race type chosen on the tournament roster. Types three and above rate the loser by the
 * winner's remaining health; lower types rate it by the finishing gap.
 *
 * @ghidraAddress USA: 0x801682d8
 */
extern s32 g_nTournamentRaceType;
/**
 * Tournament flag whose zero value requests a save after a tournament race. The results screen
 * only reads it; its writer is unrecovered.
 *
 * @ghidraAddress USA: 0x801682dc
 */
extern s32 g_nTournamentResumeFlag;
/**
 * Racer index of the player who opened the pause menu.
 *
 * @ghidraAddress USA: 0x8016a630
 */
extern s32 g_nPauseOwnerRacerIndex;
/**
 * Nonzero when a player quit the race from the pause menu without a restart, or pressed A or
 * Start to end an attract race. A tournament result then forfeits the match of the player who
 * paused.
 *
 * @ghidraAddress USA: 0x8016a634
 */
extern s32 g_nPauseFrontendTransitionRequested;
/**
 * Menu screen descriptor of the text-entry screen, opened for name entry.
 *
 * @ghidraAddress USA: 0x8010b898
 */
extern u32 g_adTextEntryScreenDescriptor[5];
/**
 * Vehicle index shown by the outcome presentation, or -1 when no portrait is shown.
 *
 * @ghidraAddress USA: 0x8017aabc
 */
extern s32 g_nPostRaceProgressionPortrait;
/**
 * Localised text identifier of the unlock notice, or zero for none.
 *
 * @ghidraAddress USA: 0x8017aac4
 */
extern s32 g_nPostRaceUnlockTextId;
/**
 * Kind of unlock earned by the race, zero for none. One through three select the secret-racer
 * presentation models and four a cheat code or series unlock.
 *
 * @ghidraAddress USA: 0x8017aac8
 */
extern s32 g_nPostRaceUnlockKind;
/**
 * Cheat-code or series index shown by a kind-four unlock notice.
 *
 * @ghidraAddress USA: 0x8017aacc
 */
extern s32 g_nPostRaceUnlockItem;
/**
 * One after results initialisation, cleared for the progression, tournament, and mode-five
 * results. While nonzero, the exit choice does not open the exit confirmation and B exits.
 *
 * @ghidraAddress USA: 0x8017ab30
 */
extern s32 g_nPostRaceResultsAnimationPhase;
/**
 * Menu choice waiting for the save sequence to finish, or -1 for none.
 *
 * @ghidraAddress USA: 0x8017ab34
 */
extern s32 g_nPostRacePendingMenuChoice;
/**
 * Nonzero when the save sequence should write the game after this race.
 *
 * @ghidraAddress USA: 0x8017ab54
 */
extern s32 g_nPostRacePendingSaveRequest;
/**
 * State of the exit confirmation: zero closed, one open, and two accepted.
 *
 * @ghidraAddress USA: 0x8017ab38
 */
extern s32 g_nPostRaceExitConfirmationActive;
/**
 * Nonzero for each controller port that had a ready Rumble Pak when the results opened.
 *
 * @ghidraAddress USA: 0x8017ab60
 */
extern s32 g_anPostRaceRumblePakPresent[4];
/**
 * Displayed pause or confirmation selection, moving towards g_nPauseMenuSelection by at most
 * 48 units per frame on the results screen.
 *
 * @ghidraAddress USA: 0x8016aa00
 */
extern s32 g_nPauseMenuSelectionSmoothed;
/**
 * Selected pause menu entry in multiples of the selection step. The results confirmation uses
 * zero for yes and 255 for no.
 *
 * @ghidraAddress USA: 0x801771b4
 */
extern s32 g_nPauseMenuSelection;
/**
 * Displayed pause confirmation selection. Values below 255 show the pause menu rows.
 *
 * @ghidraAddress USA: 0x8016a570
 */
extern s32 g_nPauseConfirmationSelectionSmoothed;
/**
 * Selected entry of the pause confirmation, zero when the pause menu opens.
 *
 * @ghidraAddress USA: 0x80175640
 */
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
