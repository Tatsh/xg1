#ifndef XG1_TOURNAMENTBRACKET_H
#define XG1_TOURNAMENTBRACKET_H

/**
 * @file
 * Tournament bracket initialisation, match resolution, roster menu callbacks, and the screens
 * and assets that the bracket uses.
 */

#include "n64/frontend/menu.h"
#include "n64/frontend/menuentry.h"
#include "n64/libultra/include/gbi.h"
#include "n64/resource/lzss.h"

/**
 * Tournament entrant editing screen descriptor.
 * @ghidraAddress USA: 0x8010d378
 */
extern MenuScreenDescriptor g_sTournamentRosterScreen;

/** Screen to restore when leaving the tournament bracket by cancellation.
 * @ghidraAddress USA: 0x8010d890
 */
extern MenuScreenDescriptor *g_pTournamentBracketReturnScreen;

/**
 * Save the heap, initialise the procedural backdrop, and load the bracket model.
 * Preserve the previous return screen when entering from vehicle selection; otherwise
 * remember the screen that preceded the transition.
 * @pre Frontend screen state and menu resource services are initialised.
 * @ghidraAddress USA: 0x800f361c
 */
void InitializeTournamentBracketScreen(void);

/** Maximum number of entrants stored in a tournament roster. */
#define TOURNAMENT_MAX_ENTRANTS 16

/** Sentinel for a bracket node without a match. */
enum {
    TOURNAMENT_MATCH_NONE = -1,      /*!< The node represents an entrant rather than a match. */
    TOURNAMENT_BRACKET_MAX_DEPTH = 3 /*!< Depth of the sixteen-entrant final. */
};

/**
 * Append the leaf entrants below a tournament bracket node in traversal order.
 * @param entrantCount Number of leaf nodes before the match-node indices.
 * @param node Leaf index, or entrantCount plus the zero-based match index.
 * @param count Nonnull output count, incremented for each appended entrant.
 * @param entrants Output array with space for every leaf below node.
 * @param match Optional output for the root match index or TOURNAMENT_MATCH_NONE.
 * @ghidraAddress USA: 0x800f22a0
 */
void CollectTournamentBracketLeafEntrants(
    s32 entrantCount, s32 node, s32 *count, s32 *entrants, s32 *match);

/** Resolve both child branches of a tournament match and their relative round.
 * A child below entrantCount is a leaf; append its index and report no child match.
 * Other children recurse through the bracket leaf collector in left-to-right order.
 * The round is the difference between the current match's remaining depth and
 * the minimum depth supported by entrantCount.
 * @param entrantCount Number of entrants in the tournament bracket.
 * @param match Zero-based match index to resolve.
 * @param leftMatch Optional output for the left child match index, or -1 for a leaf.
 * @param leftCount Nonnull output count for leftEntrants, reset to zero.
 * @param leftEntrants Writable array for left-branch leaf indices.
 * @param rightMatch Optional output for the right child match index, or -1 for a leaf.
 * @param rightCount Nonnull output count for rightEntrants, reset to zero.
 * @param rightEntrants Writable array for right-branch leaf indices.
 * @param round Nonnull output relative bracket round.
 * @pre Match and entrantCount describe a valid bracket. Entrant arrays have enough
 * space for all leaves beneath the selected branch and do not overlap counts.
 * @ghidraAddress USA: 0x800f236c
 */
void ResolveTournamentMatchBranches(s32 entrantCount,
                                    s32 match,
                                    s32 *leftMatch,
                                    s32 *leftCount,
                                    s32 *leftEntrants,
                                    s32 *rightMatch,
                                    s32 *rightCount,
                                    s32 *rightEntrants,
                                    s32 *round);

/** Main-menu entry indices used by roster editing. */
enum {
    TOURNAMENT_ROSTER_ENTRY_ADD_PLAYER = 0,    /*!< Open text entry for another entrant. */
    TOURNAMENT_ROSTER_ENTRY_DELETE_PLAYER = 1, /*!< Select an entrant for removal. */
    TOURNAMENT_ROSTER_ENTRY_RENAME_PLAYER = 2, /*!< Select an entrant for text entry. */
    TOURNAMENT_ROSTER_ENTRY_START_CUP = 4      /*!< Start the configured tournament. */
};

/** Current operation of the entrant selection list. */
enum {
    TOURNAMENT_ROSTER_EDIT_NONE = 0,          /*!< Process the main menu. */
    TOURNAMENT_ROSTER_EDIT_DELETE_PLAYER = 1, /*!< Remove the selected entrant. */
    TOURNAMENT_ROSTER_EDIT_RENAME_PLAYER = 2  /*!< Edit the selected entrant name. */
};

/**
 * Active tournament entrant count, from zero to TOURNAMENT_MAX_ENTRANTS.
 * @ghidraAddress USA: 0x801682d0
 */
extern s32 g_nTournamentEntrantCount;

/**
 * Current roster operation, one of the TOURNAMENT_ROSTER_EDIT values.
 * @ghidraAddress USA: 0x8017ac00
 */
extern s32 g_nTournamentRosterEditAction;

/**
 * Main roster menu entries, terminated by a null callback.
 * @ghidraAddress USA: 0x8010d39c
 */
extern MenuEntry g_adTournamentRosterMenuEntries[];

/**
 * Accept a new entrant after its text entry dialog finishes.
 * A full roster selects the start-cup entry. The caller ensures a free slot.
 * @param accepted Nonzero to increment the active entrant count; zero to cancel.
 * @param context Unused text entry callback context.
 * @ghidraAddress USA: 0x800f4760
 */
void AdvanceTournamentRosterEntrantCount(s32 accepted, void *context);

/**
 * Return from entrant text entry to the corresponding main-menu operation.
 * An empty roster selects add-player. The edit action is reset to NONE.
 * @param accepted Unused text entry completion status, including cancellation.
 * @param context Unused text entry callback context.
 * @ghidraAddress USA: 0x800f47ac
 */
void RefreshTournamentRosterMenuSelection(s32 accepted, void *context);

/**
 * Single relocated LZSS asset for the tournament background model.
 * @ghidraAddress USA: 0x8004b688
 */
extern RomAssetDescriptor g_adTournamentBracketBackgroundAssets[1];

/**
 * First RSP display list from the relocated tournament background asset.
 * @ghidraAddress USA: 0x8017ac10
 */
extern Gfx *g_pTournamentBracketBackgroundModel;

/**
 * Load and relocate the tournament background asset, then select its first model.
 * @ghidraAddress USA: 0x800f42a4
 */
void LoadTournamentBracketBackgroundModel(void);

/**
 * Release the procedural background and restore the screen heap checkpoint.
 * @param context Unused screen context.
 * @ghidraAddress USA: 0x800f3680
 */
void ReleaseTournamentBracketScreen(void *context);

/** Release both tournament roster entry groups and their screen resources.
 * @param context Screen context forwarded to each entry callback release.
 * @pre Roster entries and the procedural background have been initialised.
 * @ghidraAddress USA: 0x800f26e8
 */
void ReleaseTournamentRosterScreen(void *context);

#endif
