#include "n64/frontend/menupanel.h"

#define PANEL_ABS(value) ((value) < 0 ? -(value) : (value))
#define SMOOTH_PANEL_VALUE(type, value, target)                                                    \
    {                                                                                              \
        type next = ((value) * MENU_PANEL_SMOOTH_WEIGHT + (target)) / MENU_PANEL_SMOOTH_DIVISOR;   \
        if (PANEL_ABS((value) - (target)) >= MENU_PANEL_VALUE_SNAP_DISTANCE) {                     \
            if ((value) == next) {                                                                 \
                (value) = (target);                                                                \
            } else {                                                                               \
                (value) = next;                                                                    \
            }                                                                                      \
        } else {                                                                                   \
            (value) = (target);                                                                    \
        }                                                                                          \
    }

void AnimateMenuPanelTransformAndFade(
    MenuEntry *panel, s32 x, s32 y, u32 scale, s32 opacity, s32 selected, s32 snap) {
    if (snap) {
        panel->animatedX = x;
        panel->animatedY = y;
        panel->content.scale = scale;
        panel->display.opacity = opacity;
        panel->flags &= ~MENU_PANEL_ANIMATING;
        if (selected) {
            panel->transition.highlightOpacity = MENU_PANEL_HIGHLIGHT_MAX;
        } else {
            panel->transition.highlightOpacity = 0;
        }
    } else {
        if (PANEL_ABS(panel->animatedX - x) <= MENU_PANEL_POSITION_SNAP_DISTANCE &&
            PANEL_ABS(panel->animatedY - y) <= MENU_PANEL_POSITION_SNAP_DISTANCE) {
            panel->animatedX = x;
            panel->animatedY = y;
            SMOOTH_PANEL_VALUE(u32, panel->content.scale, scale);
            SMOOTH_PANEL_VALUE(u32, panel->content.scale, scale);
            SMOOTH_PANEL_VALUE(u32, panel->content.scale, scale);
            SMOOTH_PANEL_VALUE(u32, panel->content.scale, scale);
            panel->flags &= ~MENU_PANEL_ANIMATING;
        } else {
            SMOOTH_PANEL_VALUE(s32, panel->animatedX, x);
            SMOOTH_PANEL_VALUE(s32, panel->animatedY, y);
            SMOOTH_PANEL_VALUE(u32, panel->content.scale, scale);
            panel->flags |= MENU_PANEL_ANIMATING;
        }
        SMOOTH_PANEL_VALUE(s32, panel->display.opacity, opacity);
        if (selected) {
            if (panel->transition.highlightOpacity < MENU_PANEL_HIGHLIGHT_MAX) {
                panel->transition.highlightOpacity =
                    (MENU_PANEL_HIGHLIGHT_MAX - panel->transition.highlightOpacity <
                     MENU_PANEL_HIGHLIGHT_STEP) ?
                        MENU_PANEL_HIGHLIGHT_MAX :
                        panel->transition.highlightOpacity + MENU_PANEL_HIGHLIGHT_STEP;
            }
        } else if (panel->transition.highlightOpacity) {
            panel->transition.highlightOpacity =
                panel->transition.highlightOpacity < MENU_PANEL_HIGHLIGHT_STEP ?
                    0 :
                    panel->transition.highlightOpacity - MENU_PANEL_HIGHLIGHT_STEP;
        }
    }
}
