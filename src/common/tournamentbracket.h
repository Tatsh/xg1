#ifndef XG1_TOURNAMENTBRACKET_H
#define XG1_TOURNAMENTBRACKET_H

#include "lzss.h"

/** @ghidraAddress USA: 0x8004b688 */
extern LzssAssetDescriptor g_adTournamentBracketBackgroundAssets[1];

/** @ghidraAddress USA: 0x8017ac10 */
extern void *g_pTournamentBracketBackgroundModel;

/** @ghidraAddress USA: 0x800f42a4 */
void LoadTournamentBracketBackgroundModel(void);

/** @ghidraAddress USA: 0x800f3680 */
void ReleaseTournamentBracketScreen(void *context);

#endif
