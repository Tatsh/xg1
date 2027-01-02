#ifndef XG1_N64_TOURNAMENTRESULTS_H
#define XG1_N64_TOURNAMENTRESULTS_H

/**
 * @file
 * The tournament history screen shown after the final match: its bracket rounds, strings, and
 * lifecycle routines.
 */

#include "n64/frontend/menubackground.h"
#include "n64/results/postraceresults.h"
#include "n64/save/gamesavestate.h"
#include "n64/tournament/bracketbackground.h"
#include "n64/tournament/tournamentbracket.h"

/** Localised text identifiers, backdrop resources, and bracket depth of the history screen. */
enum {
    TOURNAMENT_HISTORY_TITLE = 0x5b,         /*!< Localised bracket title identifier. */
    TOURNAMENT_HISTORY_WIN_TEXT = 0xa9,      /*!< First localised win result identifier. */
    TOURNAMENT_HISTORY_LOSS_TEXT = 0xad,     /*!< First localised loss result identifier. */
    TOURNAMENT_HISTORY_NAME_TEXT = 0xb8,     /*!< Localised entrant-name label identifier. */
    TOURNAMENT_HISTORY_ROUND_TEXT = 0xbc,    /*!< Localised round label identifier. */
    TOURNAMENT_HISTORY_CHAMPION_TEXT = 0xc0, /*!< Localised champion label identifier. */
    TOURNAMENT_HISTORY_BACKGROUND_PALETTE_RESOURCE = 36, /*!< Procedural backdrop palette. */
    TOURNAMENT_HISTORY_BACKGROUND_OVERLAY_RESOURCE = 35, /*!< Procedural backdrop overlay. */
    TOURNAMENT_HISTORY_MAX_ROUNDS = 4                    /*!< Largest displayed bracket depth. */
};

/** Background animation scales for the tournament history screen. */
#define TOURNAMENT_HISTORY_PHASE_SCALE 1.0f
/** Texture scale of the procedural backdrop of the tournament screens. */
#define TOURNAMENT_HISTORY_TEXTURE_SCALE 2.0f

/** Number of bracket rounds shown in the tournament history.
 * @ghidraAddress USA: 0x8017abe0
 */
extern s32 g_nTournamentHistoryRoundCount;

/** Initialise the tournament results backdrop, row styles, and selected entrant.
 * The first custom racer whose points exceed the completed stage is selected; zero is used
 * if none does. Bracket depth decreases for entrant counts of eight or fewer.
 * @pre Tournament entrant count is between one and sixteen, inclusive. Menu resource,
 * background, sound, and heap services are initialised.
 * @ghidraAddress USA: 0x800eec44
 */
void InitializeTournamentResultsScreen(void);

/**
 * Handle a skip press, advance the tournament backdrop and row flips, and tick result timing.
 * Any A, B, G, or Start press while active opens the result outcome presentation.
 * @param input Controller states indexed by the active frontend port.
 * @param active Nonzero enables the transition input; animations always advance.
 * @pre The active controller port and tournament round count are valid.
 * @ghidraAddress USA: 0x800eeddc
 */
void UpdateTournamentResultsScreen(MenuControllerInput *input, s32 active);

/**
 * Styled-text command string `a` that draws one byte string.
 *
 * @ghidraAddress USA: 0x8009e7a8
 */
extern const char g_szTournamentHistoryAsciiFormat[];
/**
 * Styled-text command string `s` that draws one wide-character string.
 *
 * @ghidraAddress USA: 0x8009e7ac
 */
extern const char g_szTournamentHistoryWideFormat[];
/**
 * Byte string `---` drawn for a round without a recorded opponent.
 *
 * @ghidraAddress USA: 0x8009e7d0
 */
extern const char g_szTournamentHistoryMissingOpponent[];
/**
 * Styled-text command string `Cs` that sets a colour and draws a wide-character round label.
 *
 * @ghidraAddress USA: 0x8009e8d4
 */
extern const char g_szTournamentHistoryRoundFormat[];
/**
 * Styled-text command string `/rmzcs` of the history title. Its arguments are the region,
 * layout flags, font height, colour, and a wide-character string.
 *
 * @ghidraAddress USA: 0x8009e8d8
 */
extern const char g_szTournamentHistoryTitleFormat[];

/** Remove each entrant whose saved tournament points are below the current stage.
 * Each removal shifts the remaining indices left and restarts the scan until no entrant qualifies.
 * @param count Writable active length of entrants, decremented for each removal.
 * @param entrants Writable array of custom-racer indices, with count active elements.
 * @param stage Tournament stage used as the minimum saved-point threshold.
 * @pre Entrant indices identify valid saved custom racers and count fits the array.
 * @ghidraAddress USA: 0x800f253c
 */
void RemoveEliminatedTournamentEntrants(s32 *count, s32 *entrants, s32 stage);

/**
 * Draw the tournament history: the backdrop, a header row with the selected entrant as the
 * champion or by name, and one row per round with the opponent of that round and the result
 * text of the win or loss. A round without a resolved opponent shows a placeholder.
 *
 * @pre The tournament history screen is initialised.
 * @ghidraAddress USA: 0x800eeebc
 */
void RenderTournamentResultsScreen(void);

#endif
