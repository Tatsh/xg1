#include "n64/tournament/rosterentry.h"

#include "n64/frontend/menuquad.h"
#include "n64/libultra/include/io.h"
#include "n64/results/postraceresults.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"
#include "n64/tournament/tournamentroster.h"

enum {
    ROSTER_ENTRY_EVENT_UPDATE = 2,
    ROSTER_ENTRY_EVENT_INPUT = 8,
    ROSTER_ENTRY_ACTIVE_ALPHA = 64,
    ROSTER_ENTRY_INACTIVE_ALPHA = 32,
    ROSTER_ENTRY_ALPHA_SHIFT = 24,
    ROSTER_ENTRY_FONT_HEIGHT = 16,
    ROSTER_ENTRY_BASELINE_OFFSET = 13,
    ROSTER_ENTRY_TEXT_REGION_HEIGHT = 1
};

#define ROSTER_ENTRY_LIGHT_CORNER 0x00a0a0a0U
#define ROSTER_ENTRY_MIDDLE_CORNER 0x00606060U
#define ROSTER_ENTRY_DARK_CORNER 0x00404040U

s32 HandleTournamentRosterEntryEvent(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    u32 opacity;

    switch ((u32)event) {
    case ROSTER_ENTRY_EVENT_UPDATE:
        if ((u32)index < (u32)g_nTournamentEntrantCount) {
            entries[index].flags &= ~MENU_ENTRY_DISABLED;
        } else {
            entries[index].flags |= MENU_ENTRY_DISABLED;
        }
        break;
    case MENU_ENTRY_EVENT_GEOMETRY:
        opacity = (u32)index < (u32)g_nTournamentEntrantCount ? ROSTER_ENTRY_ACTIVE_ALPHA :
                                                                ROSTER_ENTRY_INACTIVE_ALPHA;
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)entries[index].x,
                                (s16)entries[index].y,
                                (s16)entries[index].width,
                                (s16)entries[index].height,
                                0,
                                0,
                                0,
                                (opacity << ROSTER_ENTRY_ALPHA_SHIFT) | ROSTER_ENTRY_LIGHT_CORNER,
                                (opacity << ROSTER_ENTRY_ALPHA_SHIFT) | ROSTER_ENTRY_MIDDLE_CORNER,
                                opacity << ROSTER_ENTRY_ALPHA_SHIFT,
                                (opacity << ROSTER_ENTRY_ALPHA_SHIFT) | ROSTER_ENTRY_DARK_CORNER);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        break;
    case MENU_ENTRY_EVENT_RECTANGLE_TEXT:
        if ((u32)index < (u32)g_nTournamentEntrantCount) {
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szTournamentRosterEntrantFormat,
                                      FONT_ALIGN_CENTER,
                                      ROSTER_ENTRY_FONT_HEIGHT,
                                      entries[index].x,
                                      entries[index].y + ROSTER_ENTRY_BASELINE_OFFSET,
                                      entries[index].width,
                                      ROSTER_ENTRY_TEXT_REGION_HEIGHT,
                                      entries[index].flags & MENU_ENTRY_SELECTED ?
                                          g_dwMenuWidgetSecondaryTextColorRgb :
                                          g_dwMenuWidgetDefaultTextColorRgb,
                                      g_adTournamentEntrantProfiles[index].identity.name);
        }
        break;
    case ROSTER_ENTRY_EVENT_INPUT:
        if (buttons & (CONT_A | CONT_START)) {
            return 1;
        }
        break;
    }
    return 0;
}
