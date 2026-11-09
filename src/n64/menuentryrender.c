#include "n64/font.h"
#include "n64/graphicsmemory.h"
#include "n64/menuentry.h"
#include "n64/sprite.h"

void RenderMenuEntryLayers(MenuEntry *entries, void *context) {
    u32 layer;
    s32 index;

    (void)context;
    for (layer = 0; layer < MENU_ENTRY_RENDER_LAYER_COUNT; layer++) {
        for (index = 0; entries[index].callback; index++) {
            if (!(entries[index].flags & MENU_ENTRY_HIDDEN) &&
                ((layer == 1 && entries[index].flags & MENU_ENTRY_FOREGROUND) ||
                 (layer == 0 && !(entries[index].flags & MENU_ENTRY_FOREGROUND)))) {
                entries[index].callback(entries, index, MENU_ENTRY_EVENT_GEOMETRY, 0, 0);
            }
        }
        BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
        for (index = 0; entries[index].callback; index++) {
            if (!(entries[index].flags & MENU_ENTRY_HIDDEN) &&
                ((layer == 1 && entries[index].flags & MENU_ENTRY_FOREGROUND) ||
                 (layer == 0 && !(entries[index].flags & MENU_ENTRY_FOREGROUND)))) {
                entries[index].callback(entries, index, MENU_ENTRY_EVENT_SPRITES, 0, 0);
            }
        }
        EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        for (index = 0; entries[index].callback; index++) {
            if (!(entries[index].flags & MENU_ENTRY_HIDDEN) &&
                ((layer == 1 && entries[index].flags & MENU_ENTRY_FOREGROUND) ||
                 (layer == 0 && !(entries[index].flags & MENU_ENTRY_FOREGROUND)))) {
                entries[index].callback(entries, index, MENU_ENTRY_EVENT_RECTANGLE_TEXT, 0, 0);
            }
        }
        SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
        for (index = 0; entries[index].callback; index++) {
            if (!(entries[index].flags & MENU_ENTRY_HIDDEN) &&
                ((layer == 1 && entries[index].flags & MENU_ENTRY_FOREGROUND) ||
                 (layer == 0 && !(entries[index].flags & MENU_ENTRY_FOREGROUND)))) {
                entries[index].callback(entries, index, MENU_ENTRY_EVENT_QUAD_TEXT, 0, 0);
            }
        }
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        for (index = 0; entries[index].callback; index++) {
            if (!(entries[index].flags & MENU_ENTRY_HIDDEN) &&
                ((layer == 1 && entries[index].flags & MENU_ENTRY_FOREGROUND) ||
                 (layer == 0 && !(entries[index].flags & MENU_ENTRY_FOREGROUND)))) {
                entries[index].callback(entries, index, MENU_ENTRY_EVENT_OVERLAY, 0, 0);
            }
        }
    }
}
