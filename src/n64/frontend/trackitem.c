#include "n64/frontend/trackitem.h"

#include "n64/libultra/include/io.h"

s32 HandleTrackSelectionItem(MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    s32 i;

    (void)context;
    switch ((u32)event) {
    case TRACK_CATEGORY_INITIALISE:
        if ((u32)entries[index].value.index < TRACK_ITEM_NORMAL_COUNT) {
            entries[index].x = TRACK_ITEM_X;
            entries[index].flags =
                (entries[index].flags | MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN) &
                ~(MENU_ENTRY_SELECTED | ARTWORK_ANIMATING);
            entries[index].y =
                ((u32)entries[index].value.index % TRACK_CATEGORY_TRACKS + 1) * TRACK_ITEM_ROW_STEP;
        } else {
            entries[index].x = TRACK_ITEM_EXTRA_X;
            entries[index].y = TRACK_ITEM_EXTRA_Y;
            entries[index].flags &= ~(MENU_ENTRY_SELECTED | MENU_ENTRY_DISABLED |
                                      MENU_ENTRY_HIDDEN | ARTWORK_ANIMATING);
            if (g_sPhysicsRaceConfiguration.recordTrackIndex == entries[index].value.index ||
                g_sPhysicsRaceConfiguration.recordTrackIndex ==
                    entries[index].value.index + TRACK_ITEM_EXTRA_SELECTION_OFFSET) {
                entries[index].flags |= MENU_ENTRY_SELECTED;
            }
        }
        entries[index].height = 0;
        entries[index].width = 0;
        entries[index].animatedX =
            index & 1 ? TRACK_CATEGORY_SCREEN_WIDTH << TRACK_CATEGORY_FIXED_SHIFT : 0;
        entries[index].animatedY =
            index & 2 ? TRACK_CATEGORY_SCREEN_HEIGHT << TRACK_CATEGORY_FIXED_SHIFT : 0;
        entries[index].content.scale = (u32)index < TRACK_CATEGORY_ROW_ENTRIES ?
                                           TRACK_CATEGORY_SMALL_SCALE :
                                           TRACK_CATEGORY_LARGE_SCALE;
        entries[index].display.opacity = 0;
        entries[index].transition.highlightOpacity = 0;
        entries[index].textScrollPosition = 0;
        break;
    case TRACK_CATEGORY_UPDATE:
        if ((u32)entries[index].value.index >= TRACK_ITEM_NORMAL_COUNT &&
            g_nExpandedTrackCategory < 0) {
            entries[index].flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
            AnimateMenuPanelTransformAndFade(&entries[index],
                                             entries[index].x << TRACK_CATEGORY_FIXED_SHIFT,
                                             entries[index].y << TRACK_CATEGORY_FIXED_SHIFT,
                                             ARTWORK_SCALE_ONE,
                                             ARTWORK_OPACITY_MAX,
                                             entries[index].flags & MENU_ENTRY_SELECTED,
                                             0);
        } else {
            if (g_nExpandedTrackCategory ==
                (u32)entries[index].value.index / TRACK_CATEGORY_TRACKS) {
                entries[index].flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
                AnimateMenuPanelTransformAndFade(
                    &entries[index],
                    TRACK_ITEM_X << TRACK_CATEGORY_FIXED_SHIFT,
                    ((u32)entries[index].value.index % TRACK_CATEGORY_TRACKS + 1) *
                            TRACK_ITEM_ROW_STEP
                        << TRACK_CATEGORY_FIXED_SHIFT,
                    ARTWORK_SCALE_ONE,
                    ARTWORK_OPACITY_MAX,
                    entries[index].flags & MENU_ENTRY_SELECTED,
                    0);
            } else {
                entries[index].flags =
                    (entries[index].flags | MENU_ENTRY_DISABLED) & ~MENU_ENTRY_SELECTED;
                AnimateMenuPanelTransformAndFade(
                    &entries[index],
                    -(index & 1) & (TRACK_CATEGORY_SCREEN_WIDTH << TRACK_CATEGORY_FIXED_SHIFT),
                    -((index & 2) != 0) &
                        (TRACK_CATEGORY_SCREEN_HEIGHT << TRACK_CATEGORY_FIXED_SHIFT),
                    (u32)index < TRACK_CATEGORY_ROW_ENTRIES ? TRACK_CATEGORY_SMALL_SCALE :
                                                              TRACK_CATEGORY_LARGE_SCALE,
                    0,
                    0,
                    0);
                if (!entries[index].display.opacity) {
                    entries[index].flags |= MENU_ENTRY_HIDDEN;
                }
            }
        }
        if (entries[index].transition.highlightOpacity) {
            entries[index].textScrollPosition++;
        } else {
            entries[index].textScrollPosition = 0;
        }
        break;
    case TRACK_CATEGORY_RENDER:
        RenderAnimatedMenuArtworkPanel(
            &entries[index],
            TRACK_ITEM_ARTWORK_WIDTH,
            TRACK_ITEM_ARTWORK_HEIGHT,
            -!!g_adPhysicsTrackRecords[entries[index].value.index].unlocked,
            (u32)entries[index].value.index >= TRACK_ITEM_NORMAL_COUNT ?
                g_wTrackSelectionExtraTrackItemSpriteHandle :
                g_wTrackSelectionItemSpriteHandle,
            g_wTrackSelectionPanelSpriteHandle,
            0,
            TRACK_ITEM_DRAW_MARQUEE,
            entries[index].textScrollPosition);
        break;
    case TRACK_CATEGORY_INPUT:
        if (buttons & (CONT_A | CONT_START)) {
            return TRACK_ITEM_ACCEPTED;
        }
        if ((u32)entries[index].value.index < TRACK_ITEM_NORMAL_COUNT &&
            buttons & (CONT_B | CONT_G)) {
            entries[index].flags &= ~MENU_ENTRY_SELECTED;
            for (i = 0; i < TRACK_CATEGORY_COUNT; i++) {
                entries[i].flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
                if (entries[i].value.index == g_nExpandedTrackCategory) {
                    entries[i].flags |= MENU_ENTRY_SELECTED;
                }
            }
            g_nExpandedTrackCategory = TRACK_ITEM_NO_EXPANSION;
            return TRACK_ITEM_COLLAPSED;
        }
        break;
    }
    return 0;
}
