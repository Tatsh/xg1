#include "n64/frontend/vehicleselectionrender.h"

#include "n64/frontend/menubackground.h"
#include "n64/frontend/selectionpanelrender.h"
#include "n64/frontend/vehicleselectionupdate.h"
#include "n64/resource/localization.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    VEHICLE_HINT_FIRST_TICK = 31,
    VEHICLE_HINT_DELAY = 30,
    VEHICLE_HINT_FULL_AT = 46,
    VEHICLE_HINT_FADE_TICKS = 16,
    VEHICLE_CONTROLS_HINT_END = 54000,
    VEHICLE_LAYOUT_HINT_END = 480,
    VEHICLE_HINT_OPACITY_STEP = 12,
    VEHICLE_HINT_FULL_OPACITY = 192,
    VEHICLE_CONTROLS_HINT_TEXT = 195,
    VEHICLE_LAYOUT_HINT_TEXT = 120,
    VEHICLE_HINT_FONT_HEIGHT = 5,
    VEHICLE_HINT_WHITE = 0xffffff,
    VEHICLE_SCREEN_WIDTH = 320,
    VEHICLE_SCREEN_HEIGHT = 240,
    VEHICLE_UNUSED_PANEL_LEFT = 160,
    VEHICLE_UNUSED_PANEL_TOP = 120,
    VEHICLE_BACKGROUND_OPACITY = 255,
    VEHICLE_CONTROLS_HINT_X = 0,
    VEHICLE_CONTROLS_HINT_Y = 28,
    VEHICLE_CONTROLS_HINT_WIDTH = 288,
    VEHICLE_LAYOUT_HINT_X = 32,
    VEHICLE_LAYOUT_HINT_Y = 44
};

void RenderVehicleSelectionScreen(void) {
    s32 index;
    s32 ticks;
    s32 opacity;
    u16 *text;

    UpdateProceduralMenuTexture();
    RenderProceduralMenuBackground(0, 0, 0, VEHICLE_BACKGROUND_OPACITY);
    if (g_nVehicleSelectionPlayerCount <= 0) {
        DrawMenuBackgroundOverlayTexture(VEHICLE_SELECTION_OVERLAY_MAX);
    }
    if (g_nVehicleSelectionUnusedPanelOpacity > 0) {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      VEHICLE_UNUSED_PANEL_LEFT,
                      VEHICLE_UNUSED_PANEL_TOP,
                      VEHICLE_SCREEN_WIDTH,
                      VEHICLE_SCREEN_HEIGHT);
        DrawMenuBackgroundOverlayTexture(g_nVehicleSelectionUnusedPanelOpacity);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      0,
                      0,
                      VEHICLE_SCREEN_WIDTH,
                      VEHICLE_SCREEN_HEIGHT);
    }
    for (index = 0; index < VEHICLE_SELECTION_PLAYER_COUNT; index++) {
        if (g_pVehicleSelectionPanels[index].state) {
            RenderVehicleSelectionPanel(&g_pVehicleSelectionPanels[index]);
        }
    }
    DrawMenuEdgeGradientFrame();
    ticks = g_nVehicleSelectionControlsHintTicks;
    if ((u32)ticks - VEHICLE_HINT_FIRST_TICK <=
        VEHICLE_CONTROLS_HINT_END - VEHICLE_HINT_FIRST_TICK - 1) {
        if (ticks < VEHICLE_HINT_FULL_AT) {
            opacity = (ticks - VEHICLE_HINT_DELAY) * VEHICLE_HINT_OPACITY_STEP;
        } else if (ticks > VEHICLE_CONTROLS_HINT_END - VEHICLE_HINT_FADE_TICKS) {
            opacity = (VEHICLE_CONTROLS_HINT_END - ticks) * VEHICLE_HINT_OPACITY_STEP;
        } else {
            opacity = VEHICLE_HINT_FULL_OPACITY;
        }
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        text = ResolveLocalizedMenuText(VEHICLE_CONTROLS_HINT_TEXT);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szSelectionPanelReadyFormat,
                                  FONT_ALIGN_RIGHT,
                                  VEHICLE_CONTROLS_HINT_X,
                                  VEHICLE_CONTROLS_HINT_Y,
                                  VEHICLE_CONTROLS_HINT_WIDTH,
                                  VEHICLE_SCREEN_HEIGHT,
                                  VEHICLE_HINT_FONT_HEIGHT,
                                  VEHICLE_HINT_WHITE,
                                  opacity,
                                  text);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        if (g_nVehicleSelectionPlayerCount >= VEHICLE_SELECTION_LAYOUT_HINT_MIN_PLAYERS) {
            g_nVehicleSelectionControlsHintTicks =
                g_nVehicleSelectionControlsHintTicks >
                        VEHICLE_CONTROLS_HINT_END - VEHICLE_HINT_FADE_TICKS ?
                    g_nVehicleSelectionControlsHintTicks :
                    VEHICLE_CONTROLS_HINT_END - VEHICLE_HINT_FADE_TICKS;
        }
    }
    ticks = g_nVehicleSelectionLayoutHintTicks;
    if ((u32)ticks - VEHICLE_HINT_FIRST_TICK < VEHICLE_LAYOUT_HINT_END - VEHICLE_HINT_FIRST_TICK) {
        if (ticks < VEHICLE_HINT_FULL_AT) {
            opacity = (ticks - VEHICLE_HINT_DELAY) * VEHICLE_HINT_OPACITY_STEP;
        } else if (ticks > VEHICLE_LAYOUT_HINT_END - VEHICLE_HINT_FADE_TICKS) {
            opacity = (VEHICLE_LAYOUT_HINT_END - ticks) * VEHICLE_HINT_OPACITY_STEP;
        } else {
            opacity = VEHICLE_HINT_FULL_OPACITY;
        }
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        text = ResolveLocalizedMenuText(VEHICLE_LAYOUT_HINT_TEXT);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szSelectionPanelReadyFormat,
                                  FONT_ALIGN_LEFT,
                                  VEHICLE_LAYOUT_HINT_X,
                                  VEHICLE_LAYOUT_HINT_Y,
                                  VEHICLE_SCREEN_WIDTH,
                                  VEHICLE_SCREEN_HEIGHT,
                                  VEHICLE_HINT_FONT_HEIGHT,
                                  VEHICLE_HINT_WHITE,
                                  opacity,
                                  text);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
    }
}
