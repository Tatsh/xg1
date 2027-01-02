#ifndef XG1_N64_RESULTSUPDATE_H
#define XG1_N64_RESULTSUPDATE_H

/**
 * @file
 * Per-frame update of the post-race results screen: its menu choices, exit confirmation, save
 * sequence, fades, and the screens it opens.
 */

#include "io.h"
#include "n64/race/raceconfiguration.h"
#include "n64/results/resultscascade.h"
#include "n64/results/resultsinit.h"

/** Save stages, menu choices, confirmation states, fade steps, sounds, and transitions. */
enum {
    RESULTS_SAVE_AWAIT_INPUT = 1,       /*!< Save stage waiting for a menu choice. */
    RESULTS_SAVE_BEGIN = 2,             /*!< Save stage entered when a choice is accepted. */
    RESULTS_SAVE_COMPLETE = 10,         /*!< Save stage after the sequence has finished. */
    RESULTS_CHOICE_NONE = -1,           /*!< No pending menu choice. */
    RESULTS_CHOICE_CONTINUE = 0,        /*!< Menu choice that advances to the next race. */
    RESULTS_CHOICE_EXIT = 1,            /*!< Menu choice that exits the results screen. */
    RESULTS_CHOICE_TRACK = 2,           /*!< Menu choice that opens track selection. */
    RESULTS_CONFIRM_CLOSED = 0,         /*!< Exit confirmation closed. */
    RESULTS_CONFIRM_OPEN = 1,           /*!< Exit confirmation open and taking input. */
    RESULTS_CONFIRM_ACCEPTED = 2,       /*!< Exit confirmation accepted. */
    RESULTS_CONFIRM_CHOICE_YES = 0,     /*!< Selection value of the yes entry. */
    RESULTS_CONFIRM_CHOICE_NO = 255,    /*!< Selection value of the no entry. */
    RESULTS_CONFIRM_MIDPOINT = 128,     /*!< Selections above this value accept no. */
    RESULTS_CONFIRM_SMOOTH_STEP = 48,   /*!< Largest per-frame move of the displayed selection. */
    RESULTS_CONFIRM_FADE_IN_STEP = 40,  /*!< Per-frame opacity gain of the open confirmation. */
    RESULTS_CONFIRM_FADE_OUT_STEP = 32, /*!< Per-frame opacity loss of the closed confirmation. */
    RESULTS_OPACITY_MAX = 255,          /*!< Full opacity. */
    RESULTS_SAVE_SPRITE_FADE_STEP = 16, /*!< Per-frame opacity change of the save sprites. */
    RESULTS_MENU_FADE_IN_STEP = 13,     /*!< Per-frame opacity gain of the results menu. */
    RESULTS_MENU_FADE_OUT_STEP = 16,    /*!< Per-frame opacity loss of the results menu. */
    RESULTS_ROW_FLIP_STEP = 14,         /*!< Degrees added to a row flip angle per step. */
    RESULTS_NAVIGATE_SOUND = 39,        /*!< Sound of a confirmation selection change. */
    RESULTS_ACCEPT_SOUND = 40,          /*!< Sound of an accepted or cancelled confirmation. */
    RESULTS_OPEN_SOUND = 42,            /*!< Sound played when the results menu appears. */
    RESULTS_ROW_FLIP_SOUND = 45,        /*!< Sound of a forced row-style flip. */
    RESULTS_MENU_SOUND_VOLUME = 0xa000, /*!< Volume of the menu sounds in 16.16 units. */
    RESULTS_OPEN_SOUND_VOLUME = 0xc000, /*!< Volume of the opening sound in 16.16 units. */
    RESULTS_ROW_FLIP_SOUND_VOLUME = 0x8000, /*!< Volume of the row-flip sound in 16.16 units. */
    RESULTS_SOUND_PAN_CENTER = 64,          /*!< Sound pan value of the centre position. */
    RESULTS_MUSIC_FADE_TICKS = 60,       /*!< Music fade duration when exiting to attract mode. */
    RESULTS_TRANSITION_WHITE = 0xffffff, /*!< Colour of the screen transitions. */
    RESULTS_TRANSITION_OPEN_STYLE = 5,   /*!< Opening style of the screen transitions. */
    RESULTS_TRANSITION_OPEN_STEP = 6,    /*!< Opening step of the ordinary transitions. */
    RESULTS_OUTCOME_OPEN_STEP = 4,       /*!< Opening step of the outcome transitions. */
    RESULTS_TRANSITION_CLOSE_STYLE = 2,  /*!< Closing style of the ordinary transitions. */
    RESULTS_TRANSITION_CLOSE_STEP = 4,   /*!< Closing step of the ordinary transitions. */
    RESULTS_OUTCOME_CLOSE_STYLE = 0,     /*!< Closing style of the outcome transition. */
    RESULTS_OUTCOME_CLOSE_STEP = 8,      /*!< Closing step of the outcome transition. */
    RESULTS_TOURNAMENT_FINAL_OFFSET = 2, /*!< Entrants minus this value is the final match. */
    RESULTS_TOURNAMENT_COMPLETED = 2     /*!< Progression result of a completed tournament. */
};

/**
 * Menu screen of the tournament history shown after the final match.
 *
 * @ghidraAddress USA: 0x8010d318
 */
extern MenuScreenDescriptor g_sTournamentResultsScreen;
/**
 * Menu screen that presents a progression or tournament outcome.
 *
 * @ghidraAddress USA: 0x8010d2f0
 */
extern MenuScreenDescriptor g_sResultOutcomePresentationScreen;
/**
 * Menu screen of the attract-mode scene playlist.
 *
 * @ghidraAddress USA: 0x8010b6b8
 */
extern MenuScreenDescriptor g_sScenePlaylistPresentationScreen;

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
/**
 * Update the results screen for one frame. The routine runs the exit confirmation, records the
 * accepted menu choice, forces an unseen points or lap-times row flip before a choice takes
 * effect, and acts on the choice after the save sequence completes. It also fades the menu,
 * the save sprites, and the confirmation, and advances the row cascade and the scene animation.
 *
 * @param input Controller input of every port.
 * @param active Nonzero when the screen accepts input this frame.
 * @pre The results screen is initialised.
 * @ghidraAddress USA: 0x800ea33c
 */
void UpdatePostRaceResultsScreen(MenuControllerInput *input, s32 active);

#endif
