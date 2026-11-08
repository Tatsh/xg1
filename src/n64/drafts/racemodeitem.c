#include "n64/drafts/racemodeitem.h"

#define ITEM_X(position)                                                                           \
    (((position) % RACE_MODE_ITEM_ROWS) * RACE_MODE_ITEM_ROW_X_STEP -                              \
     ((position) / RACE_MODE_ITEM_ROWS) * RACE_MODE_ITEM_COLUMN_STEP + RACE_MODE_ITEM_BASE_X)
#define ITEM_Y(position)                                                                           \
    (((position) % RACE_MODE_ITEM_ROWS) * RACE_MODE_ITEM_ROW_Y_STEP + RACE_MODE_ITEM_BASE_Y)
#define ITEM_ENTRY_X(position)                                                                     \
    ((position) < RACE_MODE_ITEM_ROWS ?                                                            \
         (!((position) & 1) ? RACE_MODE_ITEM_ENTRY_X_LOW << RACE_MODE_ITEM_FIXED_SHIFT :           \
                              RACE_MODE_ITEM_ENTRY_X_HIGH << RACE_MODE_ITEM_FIXED_SHIFT) :         \
         (!(((position) - 1) & 1) ? RACE_MODE_ITEM_ENTRY_X_LOW << RACE_MODE_ITEM_FIXED_SHIFT :     \
                                    RACE_MODE_ITEM_ENTRY_X_HIGH << RACE_MODE_ITEM_FIXED_SHIFT))
#define ITEM_ENTRY_Y(position)                                                                     \
    ((position) < RACE_MODE_ITEM_ROWS ?                                                            \
         (!((position) & 2) ? RACE_MODE_ITEM_ENTRY_Y_LOW << RACE_MODE_ITEM_FIXED_SHIFT :           \
                              RACE_MODE_ITEM_ENTRY_Y_HIGH << RACE_MODE_ITEM_FIXED_SHIFT) :         \
         (!(((position) - 1) & 2) ? RACE_MODE_ITEM_ENTRY_Y_LOW << RACE_MODE_ITEM_FIXED_SHIFT :     \
                                    RACE_MODE_ITEM_ENTRY_Y_HIGH << RACE_MODE_ITEM_FIXED_SHIFT))

s32 HandleRaceModeMenuItem(MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    s32 mode = entries[index].value.index;
    s32 position = g_abRaceModeItemPositions[mode];
    s32 overlay;

    (void)context;
    switch ((u32)event) {
    case RACE_MODE_ITEM_INITIALISE:
        entries[index].height = 0;
        entries[index].width = 0;
        entries[index].flags = (entries[index].flags | MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN) &
                               ~(MENU_ENTRY_SELECTED | ARTWORK_ANIMATING);
        entries[index].x = ITEM_X(position);
        entries[index].y = ITEM_Y(position);
        entries[index].animatedX = ITEM_ENTRY_X(position);
        entries[index].animatedY = ITEM_ENTRY_Y(position);
        entries[index].content.scale = RACE_MODE_ITEM_CLOSED_SCALE;
        entries[index].display.opacity = 0;
        entries[index].transition.highlightOpacity = 0;
        entries[index].textScrollPosition = RACE_MODE_ITEM_SCROLL_START;
        break;
    case RACE_MODE_ITEM_UPDATE:
        if (g_nExpandedModeCategory == g_abRaceModeCategories[mode]) {
            entries[index].flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
            AnimateMenuPanelTransformAndFade(&entries[index],
                                             ITEM_X(position) << RACE_MODE_ITEM_FIXED_SHIFT,
                                             ITEM_Y(position) << RACE_MODE_ITEM_FIXED_SHIFT,
                                             ARTWORK_SCALE_ONE,
                                             ARTWORK_OPACITY_MAX,
                                             entries[index].flags & MENU_ENTRY_SELECTED,
                                             0);
        } else {
            entries[index].flags =
                (entries[index].flags | MENU_ENTRY_DISABLED) & ~MENU_ENTRY_SELECTED;
            AnimateMenuPanelTransformAndFade(&entries[index],
                                             ITEM_ENTRY_X(position),
                                             ITEM_ENTRY_Y(position),
                                             RACE_MODE_ITEM_CLOSED_SCALE,
                                             0,
                                             0,
                                             0);
            if (!entries[index].display.opacity) {
                entries[index].flags |= MENU_ENTRY_HIDDEN;
            }
        }
        if (entries[index].transition.highlightOpacity) {
            entries[index].textScrollPosition++;
        } else {
            entries[index].textScrollPosition = RACE_MODE_ITEM_SCROLL_START;
        }
        break;
    case RACE_MODE_ITEM_RENDER:
        if ((mode == GAME_SAVE_SECOND_PROGRESSION_MODE &&
             !g_sLiveGameSave.unlocks.secondSeriesUnlocked) ||
            (mode == GAME_SAVE_THIRD_PROGRESSION_MODE &&
             !g_sLiveGameSave.unlocks.thirdSeriesUnlocked) ||
            (mode == GAME_SAVE_RESUME_PROGRESSION_MODE && !g_sSavedGameState.progressionResume) ||
            (mode == GAME_SAVE_RESUME_TOURNAMENT_MODE && !g_sSavedGameState.tournamentResume)) {
            overlay = RACE_MODE_ITEM_LOCK_OVERLAY;
        } else {
            overlay = RACE_MODE_ITEM_NO_OVERLAY;
        }
        RenderAnimatedMenuArtworkPanel(&entries[index],
                                       RACE_MODE_ITEM_ARTWORK_WIDTH,
                                       RACE_MODE_ITEM_ARTWORK_HEIGHT,
                                       overlay,
                                       g_wRaceModeSelectionItemSpriteHandle,
                                       g_wRaceModeSelectionPanelSpriteHandle,
                                       RACE_MODE_ITEM_DRAW_BACKGROUND,
                                       (u32)(mode - GAME_SAVE_SECOND_PROGRESSION_MODE) <
                                           RACE_MODE_ITEM_LOCKED_SERIES_COUNT,
                                       entries[index].textScrollPosition);
        break;
    case RACE_MODE_ITEM_INPUT:
        if (buttons & (CONT_A | CONT_START)) {
            return RACE_MODE_ITEM_ACCEPTED;
        }
        break;
    }
    return 0;
}
