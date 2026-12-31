#include "n64/tournament/tournamentbracket.h"

#ifndef XG1_TOURNAMENT_BRANCH_DEFINITION
#define XG1_TOURNAMENT_BRANCH_DEFINITION
#endif

XG1_TOURNAMENT_BRANCH_DEFINITION void ResolveTournamentMatchBranches(s32 entrantCount,
                                                                     s32 match,
                                                                     s32 *leftMatch,
                                                                     s32 *leftCount,
                                                                     s32 *leftEntrants,
                                                                     s32 *rightMatch,
                                                                     s32 *rightCount,
                                                                     s32 *rightEntrants,
                                                                     s32 *round) {
    s32 leftNode, rightNode;
    s32 leftChildMatch, leftChildNode;
    s32 rightChildMatch, rightChildNode;
    s32 matchSpan, bracketSpan, depth, minimumDepth;

    *leftCount = 0;
    *rightCount = 0;
    leftNode = match * 2;
    if (leftNode < entrantCount) {
        leftEntrants[*leftCount] = leftNode;
        (*leftCount)++;
        if (leftMatch != 0) {
            *leftMatch = TOURNAMENT_MATCH_NONE;
        }
    } else {
        leftChildMatch = leftNode - entrantCount;
        leftChildNode = leftChildMatch * 2;
        CollectTournamentBracketLeafEntrants(
            entrantCount, leftChildNode, leftCount, leftEntrants, 0);
        CollectTournamentBracketLeafEntrants(
            entrantCount, leftChildNode | 1, leftCount, leftEntrants, 0);
        if (leftMatch != 0) {
            *leftMatch = leftChildMatch;
        }
    }

    rightNode = match * 2 + 1;
    if (rightNode < entrantCount) {
        rightEntrants[*rightCount] = rightNode;
        (*rightCount)++;
        if (rightMatch != 0) {
            *rightMatch = TOURNAMENT_MATCH_NONE;
        }
    } else {
        rightChildMatch = rightNode - entrantCount;
        rightChildNode = rightChildMatch * 2;
        CollectTournamentBracketLeafEntrants(
            entrantCount, rightChildNode, rightCount, rightEntrants, 0);
        CollectTournamentBracketLeafEntrants(
            entrantCount, rightChildNode | 1, rightCount, rightEntrants, 0);
        if (rightMatch != 0) {
            *rightMatch = rightChildMatch;
        }
    }

    for (matchSpan = 2, depth = TOURNAMENT_BRACKET_MAX_DEPTH; depth > 0; depth--, matchSpan *= 2) {
        if (match >= entrantCount - matchSpan) {
            break;
        }
    }
    for (bracketSpan = 2, minimumDepth = TOURNAMENT_BRACKET_MAX_DEPTH; minimumDepth >= 0;
         minimumDepth--, bracketSpan *= 2) {
        if (bracketSpan >= entrantCount) {
            break;
        }
    }
    *round = depth - minimumDepth;
}
