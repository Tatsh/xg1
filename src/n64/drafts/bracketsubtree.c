#include "n64/drafts/bracketsubtree.h"

#define BRACKET_SUBTREE_SMALL_SCALE 1.5f
#define BRACKET_SUBTREE_FULL_SCALE 1.0f
#define BRACKET_SUBTREE_MEDIUM_SCALE 1.25f
#define BRACKET_SUBTREE_CHILD_X 64.0f

void DrawTournamentBracketSubtree(s32 x, s32 y, s32 entrantCount, s32 match) {
    s32 leftStorage[BRACKET_SUBTREE_LEAVES];
    s32 rightStorage[BRACKET_SUBTREE_LEAVES];
    s32 *leftEntrants = leftStorage;
    s32 *rightEntrants = rightStorage;
    struct {
        struct {
            s32 match;
            s32 count;
        } branches[2];
        s32 depth;
    } layout;
    s32 depth;
    s32 node, span, minimumDepth, i, end, finished, childX, childY;
    f32 scale;

    layout.branches[0].count = 0;
    layout.branches[1].count = 0;
    node = match * 2;
    if (node < entrantCount) {
        layout.branches[0].count = 1;
        leftEntrants[0] = node;
        layout.branches[0].match = TOURNAMENT_MATCH_NONE;
    } else {
        node -= entrantCount;
        CollectTournamentBracketLeafEntrants(
            entrantCount, node * 2, &layout.branches[0].count, leftEntrants, 0);
        CollectTournamentBracketLeafEntrants(
            entrantCount, (node * 2) | 1, &layout.branches[0].count, leftEntrants, 0);
        layout.branches[0].match = node;
    }
    node = match * 2 + 1;
    if (node < entrantCount) {
        rightEntrants[layout.branches[1].count] = node;
        layout.branches[1].count++;
        layout.branches[1].match = TOURNAMENT_MATCH_NONE;
    } else {
        node -= entrantCount;
        CollectTournamentBracketLeafEntrants(
            entrantCount, node * 2, &layout.branches[1].count, rightEntrants, 0);
        CollectTournamentBracketLeafEntrants(
            entrantCount, (node * 2) | 1, &layout.branches[1].count, rightEntrants, 0);
        layout.branches[1].match = node;
    }
    for (span = 2, depth = BRACKET_SUBTREE_MAX_DEPTH; depth > 0; depth--, span *= 2) {
        if (match >= entrantCount - span) {
            break;
        }
    }
    for (span = 2, minimumDepth = BRACKET_SUBTREE_MAX_DEPTH; minimumDepth >= 0;
         minimumDepth--, span *= 2) {
        if (span >= entrantCount) {
            break;
        }
    }
    layout.depth = depth - minimumDepth;
    do {
        finished = 1;
        for (i = 0; i < layout.branches[0].count; i++) {
            if (g_sLiveGameSave.customRacers[leftEntrants[i]].identity.points < match) {
                end = layout.branches[0].count - 1;
                for (; i < end; i++) {
                    leftEntrants[i] = leftEntrants[i + 1];
                }
                layout.branches[0].count--;
                finished = 0;
                break;
            }
        }
    } while (!finished);
    do {
        finished = 1;
        for (i = 0; i < layout.branches[1].count; i++) {
            if (g_sLiveGameSave.customRacers[rightEntrants[i]].identity.points < match) {
                end = layout.branches[1].count - 1;
                for (; i < end; i++) {
                    rightEntrants[i] = rightEntrants[i + 1];
                }
                layout.branches[1].count--;
                finished = 0;
                break;
            }
        }
    } while (!finished);
    DrawTournamentBracketMatchBox(x,
                                  y,
                                  match,
                                  layout.depth,
                                  layout.branches[0].match,
                                  layout.branches[0].count,
                                  leftEntrants,
                                  layout.branches[1].match,
                                  layout.branches[1].count,
                                  rightEntrants);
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
