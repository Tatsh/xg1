#ifndef XG1_RESULTSUPDATE_DRAFT_H
#define XG1_RESULTSUPDATE_DRAFT_H

#include "io.h"
#include "n64/drafts/resultscascade.h"
#include "raceconfiguration.h"
#include "resultsinit.h"

enum {
    RESULTS_SAVE_AWAIT_INPUT = 1,
    RESULTS_SAVE_BEGIN = 2,
    RESULTS_SAVE_COMPLETE = 10,
    RESULTS_CHOICE_NONE = -1,
    RESULTS_CHOICE_CONTINUE = 0,
    RESULTS_CHOICE_EXIT = 1,
    RESULTS_CHOICE_TRACK = 2,
    RESULTS_CONFIRM_CLOSED = 0,
    RESULTS_CONFIRM_OPEN = 1,
    RESULTS_CONFIRM_ACCEPTED = 2,
    RESULTS_CONFIRM_CHOICE_YES = 0,
    RESULTS_CONFIRM_CHOICE_NO = 255,
    RESULTS_CONFIRM_MIDPOINT = 128,
    RESULTS_CONFIRM_SMOOTH_STEP = 48,
    RESULTS_CONFIRM_FADE_IN_STEP = 40,
    RESULTS_CONFIRM_FADE_OUT_STEP = 32,
    RESULTS_OPACITY_MAX = 255,
    RESULTS_SAVE_SPRITE_FADE_STEP = 16,
    RESULTS_MENU_FADE_IN_STEP = 13,
    RESULTS_MENU_FADE_OUT_STEP = 16,
    RESULTS_ROW_FLIP_STEP = 14,
    RESULTS_NAVIGATE_SOUND = 39,
    RESULTS_ACCEPT_SOUND = 40,
    RESULTS_OPEN_SOUND = 42,
    RESULTS_ROW_FLIP_SOUND = 45,
    RESULTS_MENU_SOUND_VOLUME = 0xa000,
    RESULTS_OPEN_SOUND_VOLUME = 0xc000,
    RESULTS_ROW_FLIP_SOUND_VOLUME = 0x8000,
    RESULTS_SOUND_PAN_CENTER = 64,
    RESULTS_MUSIC_FADE_TICKS = 60,
    RESULTS_TRANSITION_WHITE = 0xffffff,
    RESULTS_TRANSITION_OPEN_STYLE = 5,
    RESULTS_TRANSITION_OPEN_STEP = 6,
    RESULTS_OUTCOME_OPEN_STEP = 4,
    RESULTS_TRANSITION_CLOSE_STYLE = 2,
    RESULTS_TRANSITION_CLOSE_STEP = 4,
    RESULTS_OUTCOME_CLOSE_STYLE = 0,
    RESULTS_OUTCOME_CLOSE_STEP = 8,
    RESULTS_TOURNAMENT_FINAL_OFFSET = 2,
    RESULTS_TOURNAMENT_COMPLETED = 2
};

/** @ghidraAddress USA: 0x8010d318 */
extern MenuScreenDescriptor g_sTournamentResultsScreen;
/** @ghidraAddress USA: 0x8010d2f0 */
extern MenuScreenDescriptor g_sResultOutcomePresentationScreen;
/** @ghidraAddress USA: 0x8010b6b8 */
extern MenuScreenDescriptor g_sScenePlaylistPresentationScreen;
/** @ghidraAddress USA: 0x800976a4 */
extern MenuScreenDescriptor g_sControllerPakFileManagerScreen;

/** Advance the post-race Pak save and accessory warning sequence.
 * Wait while the Pak-operation screen is present. Stage zero waits for name entry to close,
 * then records Pak availability. Stage two starts an asynchronous status poll if no usable Pak
 * exists, otherwise queues the save. Stages four and six also queue the save. Stage eight
 * finishes the sequence unless a previously present Rumble Pak changed, in which case it
 * opens a one-button dialog for the affected port. Stage ten and out-of-range stages signal
 * completion; other stages wait for asynchronous callbacks.
 * @param input Opaque menu context forwarded to Pak operations; not dereferenced here.
 * @return One when the sequence is complete, zero while waiting or dispatching work.
 * @pre Menu, Pak, and result state are initialised, and callbacks remain callable.
 * @ghidraAddress USA: 0x800e8128
 */
s32 UpdateRaceResultsSavePromptSequence(MenuControllerInput *input);
/** @ghidraAddress USA: 0x800ea33c */
void UpdatePostRaceResultsScreen(MenuControllerInput *input, s32 active);

#endif
