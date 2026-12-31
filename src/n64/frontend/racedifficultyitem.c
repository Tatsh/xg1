#include "n64/frontend/racedifficultyitem.h"

#include "io.h"
#include "n64/frontend/artworkpanel.h"
#include "n64/frontend/menupanel.h"

#define DIFFICULTY_X(value)                                                                        \
    (((value) % RACE_DIFFICULTY_OPTION_COUNT) * RACE_DIFFICULTY_X_STEP + RACE_DIFFICULTY_BASE_X)
#define DIFFICULTY_Y(value)                                                                        \
    (((value) % RACE_DIFFICULTY_OPTION_COUNT) * RACE_DIFFICULTY_Y_STEP + RACE_DIFFICULTY_BASE_Y)

s32 HandleRaceDifficultyMenuItem(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    s32 difficulty = entries[index].value.index;
    MenuEntry *panel = &entries[index];

    (void)context;
    switch ((u32)event) {
    case MENU_ENTRY_EVENT_INITIALIZE:
        panel->flags = (panel->flags | MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN) &
                       ~(MENU_ENTRY_SELECTED | MENU_PANEL_ANIMATING);
        panel->animatedX = RACE_DIFFICULTY_CLOSED_X << RACE_DIFFICULTY_FIXED_SHIFT;
        panel->animatedY = RACE_DIFFICULTY_CLOSED_Y << RACE_DIFFICULTY_FIXED_SHIFT;
        panel->height = 0;
        panel->content.scale = RACE_DIFFICULTY_CLOSED_SCALE;
        panel->width = 0;
        panel->display.opacity = 0;
        panel->transition.highlightOpacity = 0;
        panel->x = DIFFICULTY_X(difficulty);
        panel->y = DIFFICULTY_Y(difficulty);
        break;
    case MENU_ENTRY_EVENT_UPDATE:
        if (g_nExpandedModeCategory == RACE_MODE_VIEW_DIFFICULTY) {
            panel->flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
            AnimateMenuPanelTransformAndFade(
                panel,
                DIFFICULTY_X(difficulty) << RACE_DIFFICULTY_FIXED_SHIFT,
                DIFFICULTY_Y(difficulty) << RACE_DIFFICULTY_FIXED_SHIFT,
                ARTWORK_SCALE_ONE,
                ARTWORK_OPACITY_MAX,
                panel->flags & MENU_ENTRY_SELECTED,
                0);
        } else {
            panel->flags = (panel->flags | MENU_ENTRY_DISABLED) & ~MENU_ENTRY_SELECTED;
            AnimateMenuPanelTransformAndFade(
                panel,
                RACE_DIFFICULTY_CLOSED_X << RACE_DIFFICULTY_FIXED_SHIFT,
                RACE_DIFFICULTY_CLOSED_Y << RACE_DIFFICULTY_FIXED_SHIFT,
                RACE_DIFFICULTY_CLOSED_SCALE,
                0,
                0,
                0);
            if (!panel->display.opacity) {
                panel->flags |= MENU_ENTRY_HIDDEN;
            }
        }
        break;
    case MENU_ENTRY_EVENT_GEOMETRY:
        RenderAnimatedMenuArtworkPanel(panel,
                                       RACE_DIFFICULTY_ARTWORK_WIDTH,
                                       RACE_DIFFICULTY_ARTWORK_HEIGHT,
                                       RACE_DIFFICULTY_NO_OVERLAY,
                                       g_wRaceModeSelectionItemSpriteHandle,
                                       g_wRaceModeSelectionPanelSpriteHandle,
                                       RACE_DIFFICULTY_DRAW_BACKGROUND,
                                       0,
                                       0);
        break;
    case MENU_ENTRY_EVENT_INPUT:
        if (buttons & (CONT_A | CONT_START)) {
            return RACE_DIFFICULTY_ACCEPTED;
        }
        break;
    }
    return 0;
}
