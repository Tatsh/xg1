#include "n64/frontend/modecategoryitem.h"

#include "io.h"

s32 HandleModeCategoryMenuItem(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    ModeCategoryDecoration *decoration;

    (void)context;
    switch ((u32)event) {
    case MODE_CATEGORY_ITEM_INITIALISE:
        entries[index].flags &=
            ~(MENU_ENTRY_SELECTED | MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN | MENU_PANEL_ANIMATING);
        if (g_abRaceModeCategories[g_sLiveGameSave.selectedRaceMode] ==
            entries[index].value.index) {
            entries[index].flags |= MENU_ENTRY_SELECTED;
        }
        entries[index].x = g_anModeCategoryRestingX[entries[index].value.index];
        entries[index].y = g_anModeCategoryRestingY[entries[index].value.index];
        entries[index].height = 0;
        entries[index].width = 0;
        entries[index].animatedX =
            index & 1 ? MODE_CATEGORY_ITEM_SCREEN_WIDTH << MODE_CATEGORY_ITEM_FIXED_SHIFT : 0;
        entries[index].animatedY =
            index & 2 ? MODE_CATEGORY_ITEM_SCREEN_HEIGHT << MODE_CATEGORY_ITEM_FIXED_SHIFT : 0;
        entries[index].content.scale = (u32)index < MODE_CATEGORY_ITEM_SMALL_ENTRIES ?
                                           MODE_CATEGORY_ITEM_SMALL_SCALE :
                                           MODE_CATEGORY_ITEM_LARGE_SCALE;
        entries[index].display.opacity = 0;
        entries[index].transition.highlightOpacity = 0;
        for (decoration = g_apModeCategoryDecorations[index]; decoration->spriteIndex >= 0;
             decoration++) {
            decoration->age = MODE_CATEGORY_ITEM_INACTIVE_DECORATION;
            decoration->x = 0;
            decoration->y = 0;
            decoration->velocityX = 0;
            decoration->velocityY = 0;
            decoration->scale = 0;
        }
        break;
    case MODE_CATEGORY_ITEM_UPDATE:
        if (g_nExpandedModeCategory < 0) {
            entries[index].flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
            AnimateMenuPanelTransformAndFade(&entries[index],
                                             g_anModeCategoryRestingX[entries[index].value.index]
                                                 << MODE_CATEGORY_ITEM_FIXED_SHIFT,
                                             g_anModeCategoryRestingY[entries[index].value.index]
                                                 << MODE_CATEGORY_ITEM_FIXED_SHIFT,
                                             entries[index].transition.highlightOpacity *
                                                     MODE_CATEGORY_ITEM_HIGHLIGHT_SCALE_STEP +
                                                 MODE_CATEGORY_ITEM_BASE_SCALE,
                                             MODE_PANEL_FULL_OPACITY,
                                             entries[index].flags & MENU_ENTRY_SELECTED,
                                             0);
        } else {
            if (g_nExpandedModeCategory == entries[index].value.index) {
                entries[index].flags = (entries[index].flags | MENU_ENTRY_DISABLED) &
                                       ~(MENU_ENTRY_SELECTED | MENU_ENTRY_HIDDEN);
                AnimateMenuPanelTransformAndFade(
                    &entries[index],
                    MODE_CATEGORY_ITEM_EXPANDED_X << MODE_CATEGORY_ITEM_FIXED_SHIFT,
                    MODE_CATEGORY_ITEM_EXPANDED_Y << MODE_CATEGORY_ITEM_FIXED_SHIFT,
                    MODE_CATEGORY_ITEM_LARGE_SCALE,
                    MODE_CATEGORY_ITEM_EXPANDED_OPACITY,
                    0,
                    0);
            } else {
                entries[index].flags =
                    (entries[index].flags | MENU_ENTRY_DISABLED) & ~MENU_ENTRY_SELECTED;
                AnimateMenuPanelTransformAndFade(
                    &entries[index],
                    -(index & 1) &
                        (MODE_CATEGORY_ITEM_SCREEN_WIDTH << MODE_CATEGORY_ITEM_FIXED_SHIFT),
                    -((index & 2) != 0) &
                        (MODE_CATEGORY_ITEM_SCREEN_HEIGHT << MODE_CATEGORY_ITEM_FIXED_SHIFT),
                    (u32)index < MODE_CATEGORY_ITEM_SMALL_ENTRIES ? MODE_CATEGORY_ITEM_SMALL_SCALE :
                                                                    MODE_CATEGORY_ITEM_LARGE_SCALE,
                    0,
                    0,
                    0);
                if (!entries[index].display.opacity) {
                    entries[index].flags |= MENU_ENTRY_HIDDEN;
                }
            }
        }
        if (entries[index].transition.highlightOpacity > MODE_CATEGORY_ITEM_FOREGROUND_THRESHOLD) {
            entries[index].flags |= MODE_CATEGORY_ITEM_FOREGROUND;
        } else {
            entries[index].flags &= ~MODE_CATEGORY_ITEM_FOREGROUND;
        }
        UpdateModeCategoryDecorativeSprites(&entries[index], index);
        break;
    case MODE_CATEGORY_ITEM_RENDER:
        RenderModeCategoryPanel(&entries[index], index);
        break;
    case MODE_CATEGORY_ITEM_INPUT:
        if (buttons & (CONT_A | CONT_START)) {
            return MODE_CATEGORY_ITEM_ACCEPTED;
        }
        break;
    }
    return 0;
}
