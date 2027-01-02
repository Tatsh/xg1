#ifndef XG1_N64_TOURNAMENTROSTER_H
#define XG1_N64_TOURNAMENTROSTER_H

/**
 * @file
 * Tournament roster screen state, entrant profiles, and the routines that initialise, update, and
 * render the screen.
 */

#include "n64/save/saveprofile.h"
#include "n64/tournament/rosterentry.h"
#include "n64/tournament/tournamentbracket.h"

/** Roster input, dialogue, sound, and transition parameters. */
enum {
    TOURNAMENT_ROSTER_ENTRY_RACE_TYPE = 3,        /*!< Race type selector in the main menu. */
    TOURNAMENT_ROSTER_ENTRY_CANCEL = 5,           /*!< Return to race mode selection. */
    TOURNAMENT_ROSTER_MIN_ENTRANTS = 2,           /*!< Minimum entrant count for a cup. */
    TOURNAMENT_ROSTER_ADD_PROMPT = 0x58,          /*!< Localised prompt for a new entrant. */
    TOURNAMENT_ROSTER_RENAME_PROMPT = 0x5e,       /*!< Localised prompt for an existing entrant. */
    TOURNAMENT_ROSTER_VISIBILITY_FULL = 256,      /*!< Fully visible animation weight. */
    TOURNAMENT_ROSTER_VISIBILITY_STEP = 32,       /*!< Animation weight change per update. */
    TOURNAMENT_ROSTER_SOUND_VOLUME = 0xa000,      /*!< Cancel sound volume. */
    TOURNAMENT_ROSTER_SOUND_PAN_CENTER = 64,      /*!< Cancel sound centre pan. */
    TOURNAMENT_ROSTER_OPEN_STYLE = 5,             /*!< Opening transition style on return. */
    TOURNAMENT_ROSTER_OPEN_STEP = 6,              /*!< Opening transition step on return. */
    TOURNAMENT_ROSTER_CLOSE_STYLE = 3,            /*!< Closing transition style on return. */
    TOURNAMENT_ROSTER_CLOSE_STEP = 4,             /*!< Closing transition step on return. */
    TOURNAMENT_ROSTER_TRANSITION_WHITE = 0xffffff /*!< Transition RGB colour. */
};

/**
 * Selectable entrant rows, followed by one null-callback terminator.
 * @ghidraAddress USA: 0x8010d508
 */
extern MenuEntry g_adTournamentRosterEntrantEntries[TOURNAMENT_MAX_ENTRANTS + 1];

/**
 * Saved entrant profiles, including inactive slots after the active entrant count.
 * @ghidraAddress USA: 0x801682e0
 */
extern DriverSaveProfileCandidate g_adTournamentEntrantProfiles[TOURNAMENT_MAX_ENTRANTS];

/**
 * Edit action retained for the entrant-list heading during its closing animation.
 * @ghidraAddress USA: 0x8017ac04
 */
extern s32 g_nTournamentRosterLastEditAction;

/**
 * Main-menu visibility weight from 0 to 256, also used for colour and position.
 * @ghidraAddress USA: 0x8017ac08
 */
extern s32 g_nTournamentRosterMainVisibility;

/**
 * Entrant-list visibility weight from 0 to 256, also used for colour and position.
 * @ghidraAddress USA: 0x8017ac0c
 */
extern s32 g_nTournamentRosterListVisibility;

/**
 * Tournament race type copied from the main-menu selector when starting a cup.
 * @ghidraAddress USA: 0x801682d8
 */
extern s32 g_nTournamentRaceType;

/**
 * Race mode selection screen used when exiting roster editing.
 * @ghidraAddress USA: 0x8010c4a0
 */
extern MenuScreenDescriptor g_sRaceModeSelectionScreen;

/** Initialise both roster menus and their animated tournament background.
 * @param context Screen context forwarded to menu widget initialisation.
 * @pre Tournament menu entries and background resources are available.
 * @ghidraAddress USA: 0x800f25f4
 */
void InitializeTournamentRosterScreen(void *context);

/**
 * Update roster availability, editing, and animation for one menu frame.
 * Deleting an entrant rotates its complete profile to the final inactive slot.
 * Animation and background updates also execute when input is inactive.
 * @param input Controller input array indexed by the active frontend port.
 * @param active Nonzero to process controller input; zero to animate only.
 * @ghidraAddress USA: 0x800f273c
 */
void UpdateTournamentRosterScreen(MenuControllerInput *input, s32 active);

/**
 * Zero-terminated shadow, text-region, alignment, font-height, and opaque RGB commands.
 * @ghidraAddress USA: 0x8009e9b8
 */
extern const char g_szTournamentRosterHeadingStyle[6];

/**
 * Zero-terminated alpha and wide-string commands for each visible heading.
 * @ghidraAddress USA: 0x8009e9c0
 */
extern const char g_szTournamentRosterHeadingFormat[3];

/**
 * Draw the background, both roster menus, visible headings, separators, and panel borders.
 * Menu colours and opacity follow their visibility weights. Heading opacity saturates at 255.
 * Shared widget style describes the entrant list after rendering.
 * @param context Screen callback context forwarded to both menu-layer render calls.
 * @pre Visibility weights are from zero through 256. Menu, font, background, graphics, and
 * quad-batch storage must be initialised with sufficient writable capacity for the frame.
 * @ghidraAddress USA: 0x800f2dcc
 */
void RenderTournamentRosterScreen(void *context);

#endif
