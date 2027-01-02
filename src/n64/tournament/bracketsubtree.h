#ifndef XG1_N64_BRACKETSUBTREE_H
#define XG1_N64_BRACKETSUBTREE_H

/**
 * @file
 * Recursive drawing of a tournament bracket subtree and its child offsets per depth.
 */

#include "n64/tournament/bracketmatch.h"
#include "n64/tournament/tournamentbracket.h"

/** Tournament tree dimensions and entrant-count thresholds. */
enum {
    BRACKET_SUBTREE_LEAVES = TOURNAMENT_MAX_ENTRANTS / 2, /*!< Maximum leaves below one branch. */
    BRACKET_SUBTREE_MAX_DEPTH = TOURNAMENT_BRACKET_MAX_DEPTH, /*!< Depth of the final. */
    BRACKET_SUBTREE_SMALL_LIMIT = 5, /*!< Exclusive entrant limit for scale 1.5. */
    BRACKET_SUBTREE_MEDIUM_LIMIT = 9 /*!< Exclusive entrant limit for scale 1.25. */
};

/**
 * Vertical child offsets before scaling, indexed by relative bracket depth from zero to three.
 * The four signed values are 5, 11, 22, and 44 pixels.
 * @ghidraAddress USA: 0x8010d894
 */
extern const s32 g_anTournamentBracketChildOffsets[BRACKET_SUBTREE_MAX_DEPTH + 1];

/**
 * Draw a match followed recursively by its upper and lower match branches.
 * Both branches collect leaves in traversal order, then discard entrants with saved points below
 * match. Repeated passes remove one entrant at a time without changing the retained order.
 * The current box is drawn before descendant boxes. Coordinates truncate single-precision
 * offsets towards zero. Entrant counts below five use scale 1.5, counts below nine use 1.25,
 * and larger counts use 1.0. The match-box callback can change saved points and offset values
 * before descendant processing.
 * @param x Horizontal match-box coordinate, in pixels.
 * @param y Vertical match-box coordinate, in pixels.
 * @param entrantCount Number of entrants from two through sixteen.
 * @param match Zero-based internal match index from zero through entrantCount minus two.
 * @pre Saved entrant profiles are readable. Coordinates and intermediate arithmetic fit signed
 * integers. The caller provides sufficient graphics storage and stack for recursive rendering.
 * @ghidraAddress USA: 0x800f3c80
 */
void DrawTournamentBracketSubtree(s32 x, s32 y, s32 entrantCount, s32 match);

#endif
