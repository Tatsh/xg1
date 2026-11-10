#ifndef XG1_RACEMODESELECTION_H
#define XG1_RACEMODESELECTION_H

#include "n64/menuentry.h"

/** Expanded selector used after choosing a mode requiring a difficulty selection. */
enum { RACE_MODE_VIEW_DIFFICULTY = 4 /*!< Expose the three difficulty choice panels. */ };

/** Category, mode, and difficulty widget descriptors, followed by a null callback terminator.
 * Entries zero through three are categories, four through fifteen are race modes, and sixteen
 * through eighteen are difficulty choices. Difficulty selectors are zero, one, and two.
 * @ghidraAddress USA: 0x8010c4d4
 */
extern MenuEntry g_adRaceModeSelectionMenuEntries[];

/** Loaded item artwork resource shared by mode, difficulty, and category rendering.
 * @ghidraAddress USA: 0x8017a9c0
 */
extern u16 g_wRaceModeSelectionItemSpriteHandle;

/** Loaded panel artwork resource passed to mode and difficulty artwork rendering.
 * @ghidraAddress USA: 0x8017a9c2
 */
extern u16 g_wRaceModeSelectionPanelSpriteHandle;

/** Loaded decoration resource released when the mode-selection screen closes.
 * @ghidraAddress USA: 0x8017a9c4
 */
extern u16 g_wRaceModeSelectionDecorationSpriteHandle;

/** Expanded category zero through three, difficulty view four, or a negative collapsed view.
 * @ghidraAddress USA: 0x8017a9c8
 */
extern s32 g_nExpandedModeCategory;

/** Stop scene animation, release shared artwork and widgets, then restore the heap checkpoint.
 * @param context Unused release context; widget release callbacks receive null.
 * @pre The mode screen has initialised its three resource handles and terminated widget array.
 * Widget release callbacks preserve readable descriptor storage until traversal completes.
 * The screen's heap checkpoint is active, and no released storage remains in use.
 * @ghidraAddress USA: 0x800dd2f8
 */
void ReleaseRaceModeSelectionMenu(void *context);

#endif
