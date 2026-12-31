#include "n64/tournament/bracketsubtree.h"

#define BRACKET_SUBTREE_SMALL_SCALE 1.5f
#define BRACKET_SUBTREE_FULL_SCALE 1.0f
#define BRACKET_SUBTREE_MEDIUM_SCALE 1.25f
#define BRACKET_SUBTREE_CHILD_X 64.0f

#define XG1_TOURNAMENT_BRANCH_DEFINITION extern __inline__
#include "n64/tournament/tournamentbranch.c"
#undef XG1_TOURNAMENT_BRANCH_DEFINITION

#define XG1_TOURNAMENT_REMOVE_DEFINITION extern __inline__
#include "n64/tournament/tournamententrantremove.c"
#undef XG1_TOURNAMENT_REMOVE_DEFINITION

void DrawTournamentBracketSubtree(s32 x, s32 y, s32 entrantCount, s32 match) {
    s32 leftStorage[BRACKET_SUBTREE_LEAVES];
    s32 rightStorage[BRACKET_SUBTREE_LEAVES];
    struct {
        struct {
            s32 match;
            s32 count;
        } branches[2];
        s32 depth;
    } layout;
    s32 childX, childY;
    f32 scale;

    ResolveTournamentMatchBranches(entrantCount,
                                   match,
                                   &layout.branches[0].match,
                                   &layout.branches[0].count,
                                   leftStorage,
                                   &layout.branches[1].match,
                                   &layout.branches[1].count,
                                   rightStorage,
                                   &layout.depth);
    RemoveEliminatedTournamentEntrants(&layout.branches[0].count, leftStorage, match);
    RemoveEliminatedTournamentEntrants(&layout.branches[1].count, rightStorage, match);
    DrawTournamentBracketMatchBox(x,
                                  y,
                                  match,
                                  layout.depth,
                                  layout.branches[0].match,
                                  layout.branches[0].count,
                                  leftStorage,
                                  layout.branches[1].match,
                                  layout.branches[1].count,
                                  rightStorage);
    if (entrantCount < BRACKET_SUBTREE_SMALL_LIMIT) {
        scale = BRACKET_SUBTREE_SMALL_SCALE;
    } else {
        scale = BRACKET_SUBTREE_FULL_SCALE;
        if (entrantCount < BRACKET_SUBTREE_MEDIUM_LIMIT) {
            scale = BRACKET_SUBTREE_MEDIUM_SCALE;
        }
    }
    if (layout.branches[0].match >= 0) {
        childX = x - scale * BRACKET_SUBTREE_CHILD_X;
        childY = y - (f32)g_anTournamentBracketChildOffsets[layout.depth] * scale;
        DrawTournamentBracketSubtree(childX, childY, entrantCount, layout.branches[0].match);
    }
    if (layout.branches[1].match >= 0) {
        childX = x - scale * BRACKET_SUBTREE_CHILD_X;
        childY = y + (f32)g_anTournamentBracketChildOffsets[layout.depth] * scale;
        DrawTournamentBracketSubtree(childX, childY, entrantCount, layout.branches[1].match);
    }
}
