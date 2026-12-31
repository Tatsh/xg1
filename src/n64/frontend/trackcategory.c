#include "n64/frontend/trackcategory.h"

#include "io.h"

s32 HandleTrackCategoryMenuItem(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    s32 x, y, i, found;
    MenuEntry *panel;

    (void)context;
    switch ((u32)event) {
    case TRACK_CATEGORY_INITIALISE:
        entries[index].flags &=
            ~(MENU_ENTRY_SELECTED | MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN | ARTWORK_ANIMATING);
        if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_LABELS) {
            if (g_sPhysicsRaceConfiguration.recordTrackIndex / TRACK_CATEGORY_TRACKS ==
                    entries[index].value.index ||
                g_sPhysicsRaceConfiguration.recordTrackIndex ==
                    entries[index].value.index + TRACK_CATEGORY_EXTRA_TRACK_BASE) {
                entries[index].flags |= MENU_ENTRY_SELECTED;
            }
        } else if (g_sPhysicsRaceConfiguration.recordTrackIndex / TRACK_CATEGORY_TRACKS ==
                   entries[index].value.index) {
            entries[index].flags |= MENU_ENTRY_SELECTED;
        }
        entries[index].x =
            g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_LABELS ?
                ((entries[index].value.index == TRACK_CATEGORY_MODE5_LOWER_RIGHT ||
                  entries[index].value.index == TRACK_CATEGORY_MODE5_UPPER_RIGHT) ?
                     TRACK_CATEGORY_RIGHT :
                     TRACK_CATEGORY_LEFT) :
                ((entries[index].value.index & 2) ? TRACK_CATEGORY_RIGHT : TRACK_CATEGORY_LEFT);
        entries[index].y =
            g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_LABELS ?
                ((entries[index].value.index == TRACK_CATEGORY_MODE5_LOWER_RIGHT ||
                  entries[index].value.index == TRACK_CATEGORY_MODE5_LOWER_LEFT) ?
                     TRACK_CATEGORY_BOTTOM :
                     TRACK_CATEGORY_TOP) :
                ((entries[index].value.index & 1) ? TRACK_CATEGORY_BOTTOM : TRACK_CATEGORY_TOP);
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
        break;
    case TRACK_CATEGORY_UPDATE:
        if (g_nExpandedTrackCategory < 0) {
            MenuEntry *categoryPanel;

            entries[index].flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
            categoryPanel = &entries[index];
            x = g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_LABELS ?
                    ((categoryPanel->value.index == TRACK_CATEGORY_MODE5_LOWER_RIGHT ||
                      categoryPanel->value.index == TRACK_CATEGORY_MODE5_UPPER_RIGHT) ?
                         TRACK_CATEGORY_RIGHT << TRACK_CATEGORY_FIXED_SHIFT :
                         TRACK_CATEGORY_LEFT << TRACK_CATEGORY_FIXED_SHIFT) :
                    ((categoryPanel->value.index & 2) ?
                         TRACK_CATEGORY_RIGHT << TRACK_CATEGORY_FIXED_SHIFT :
                         TRACK_CATEGORY_LEFT << TRACK_CATEGORY_FIXED_SHIFT);
            y = g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_LABELS ?
                    ((entries[index].value.index == TRACK_CATEGORY_MODE5_LOWER_RIGHT ||
                      entries[index].value.index == TRACK_CATEGORY_MODE5_LOWER_LEFT) ?
                         TRACK_CATEGORY_BOTTOM << TRACK_CATEGORY_FIXED_SHIFT :
                         TRACK_CATEGORY_TOP << TRACK_CATEGORY_FIXED_SHIFT) :
                    ((entries[index].value.index & 1) ?
                         TRACK_CATEGORY_BOTTOM << TRACK_CATEGORY_FIXED_SHIFT :
                         TRACK_CATEGORY_TOP << TRACK_CATEGORY_FIXED_SHIFT);
            AnimateMenuPanelTransformAndFade(categoryPanel,
                                             x,
                                             y,
                                             ARTWORK_SCALE_ONE,
                                             ARTWORK_OPACITY_MAX,
                                             entries[index].flags & MENU_ENTRY_SELECTED,
                                             0);
        } else {
            if (g_nExpandedTrackCategory == entries[index].value.index) {
                entries[index].flags = (entries[index].flags | MENU_ENTRY_DISABLED) &
                                       ~(MENU_ENTRY_SELECTED | MENU_ENTRY_HIDDEN);
                AnimateMenuPanelTransformAndFade(
                    &entries[index],
                    TRACK_CATEGORY_EXPANDED_X << TRACK_CATEGORY_FIXED_SHIFT,
                    TRACK_CATEGORY_EXPANDED_Y << TRACK_CATEGORY_FIXED_SHIFT,
                    TRACK_CATEGORY_EXPANDED_SCALE,
                    TRACK_CATEGORY_EXPANDED_OPACITY,
                    0,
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
        break;
    case TRACK_CATEGORY_RENDER:
        RenderAnimatedMenuArtworkPanel(&entries[index],
                                       TRACK_CATEGORY_ARTWORK_WIDTH,
                                       TRACK_CATEGORY_ARTWORK_HEIGHT,
                                       TRACK_CATEGORY_NO_OVERLAY,
                                       g_wTrackSelectionItemSpriteHandle,
                                       g_wTrackSelectionPanelSpriteHandle,
                                       0,
                                       0,
                                       0);
        break;
    case TRACK_CATEGORY_INPUT:
        if (buttons & (CONT_A | CONT_START)) {
            if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_LABELS) {
                return TRACK_CATEGORY_ACCEPTED;
            }
            g_nExpandedTrackCategory = entries[index].value.index;
            found = 0;
            entries[index].flags &= ~MENU_ENTRY_SELECTED;
            for (i = 0; i < TRACK_CATEGORY_TRACKS; i++) {
                panel = &entries[i + g_nExpandedTrackCategory * TRACK_CATEGORY_TRACKS +
                                 TRACK_CATEGORY_COUNT];
                panel->flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
                if (g_sPhysicsRaceConfiguration.recordTrackIndex == panel->value.index) {
                    panel->flags |= MENU_ENTRY_SELECTED;
                    found = 1;
                }
            }
            if (!found) {
                entries[TRACK_CATEGORY_COUNT + g_nExpandedTrackCategory * TRACK_CATEGORY_TRACKS]
                    .flags |= MENU_ENTRY_SELECTED;
            }
            return TRACK_CATEGORY_OPENED;
        }
        break;
    }
    return 0;
}
