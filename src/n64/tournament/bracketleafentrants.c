#include "common/memory.h"
#include "n64/frontend/menubackground.h"
#include "n64/tournament/tournamentbracket.h"

void CollectTournamentBracketLeafEntrants(
    s32 entrantCount, s32 node, s32 *count, s32 *entrants, s32 *match) {
    s32 matchIndex;

    if (node < entrantCount) {
        entrants[*count] = node;
        (*count)++;
        if (match != 0) {
            *match = TOURNAMENT_MATCH_NONE;
        }
    } else {
        matchIndex = node - entrantCount;
        CollectTournamentBracketLeafEntrants(entrantCount, matchIndex * 2, count, entrants, 0);
        CollectTournamentBracketLeafEntrants(
            entrantCount, (matchIndex * 2) | 1, count, entrants, 0);
        if (match != 0) {
            *match = matchIndex;
        }
    }
}
