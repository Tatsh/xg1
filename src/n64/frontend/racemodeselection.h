#ifndef XG1_RACEMODESELECTION_H
#define XG1_RACEMODESELECTION_H

/**
 * @file
 * Race-mode selection screen widgets, artwork handles, expanded category, and screen callbacks.
 */

#include "n64/frontend/menuentry.h"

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

/** Load the mode menu and restore selection according to the preceding screen.
 * Save a heap checkpoint, load scene 18 and three artwork resources, collapse categories,
 * reset title and frame state, and measure localised text 103 at font height 48. The scroll
 * span is the unsigned 16-bit measured width plus 320 pixels; both scroll positions begin
 * at minus one and both speeds at zero. Pass context to widget initialisation; its native
 * implementation dispatches initialisation callbacks with null callback contexts.
 * Then read the preceding screen. Returning from options selects category three. Returning
 * from track, tournament-roster, or vehicle selection opens difficulty for single race and
 * the three progression series, selecting entry sixteen plus current difficulty. Other modes
 * open their category and select the first matching mode entry from four through fifteen.
 * An absent match does not request selection. Other preceding screens retain callback selection.
 * @param context Opaque initialisation-service context, unused by the native service.
 * @pre Resource and font services and terminated widget storage are valid. For returning
 * selection screens, non-difficulty modes index the thirteen-byte category table. Difficulty
 * plus sixteen is representable and identifies an available entry. Callbacks preserve valid
 * storage; their changes to preceding screen, mode, difficulty, and entries are observed.
 * Resource failures are not checked; returned handles narrow to sixteen bits.
 * @ghidraAddress USA: 0x800dd120
 */
void InitializeRaceModeSelectionMenu(void *context);

/** Stop scene animation, release shared artwork and widgets, then restore the heap checkpoint.
 * @param context Unused release context; widget release callbacks receive null.
 * @pre The mode screen has initialised its three resource handles and terminated widget array.
 * Widget release callbacks preserve readable descriptor storage until traversal completes.
 * The screen's heap checkpoint is active, and no released storage remains in use.
 * @ghidraAddress USA: 0x800dd2f8
 */
void ReleaseRaceModeSelectionMenu(void *context);

#endif
