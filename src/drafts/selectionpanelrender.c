#include "selectionpanelrender.h"

void RenderVehicleSelectionPanel(VehicleSelectionPanel *panel) {
    s32 centerX;
    s32 centerY;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    Vp *viewport;
    s32 scanMode;
    s32 nameX;
    s32 nameY;
    const u16 *readyText;

    centerX = (s32)((panel->left + panel->right + SELECTION_PANEL_CENTER_BIAS) *
                    SELECTION_PANEL_CENTER_SCALE);
    centerY = (s32)((panel->top + panel->bottom + SELECTION_PANEL_CENTER_BIAS) *
                    SELECTION_PANEL_CENTER_SCALE);
    left = (s32)panel->left;
    right = (s32)panel->right;
    top = (s32)panel->top;
    bottom = (s32)panel->bottom;
    viewport = &panel->viewports[g_nViewportMatrixBank];
    if (left < right - SELECTION_PANEL_MINIMUM_EXTENT &&
        top < bottom - SELECTION_PANEL_MINIMUM_EXTENT) {
        viewport->vp.vscale[0] = (s16)((panel->right - panel->left) * 2.0f);
        viewport->vp.vscale[1] = (s16)((panel->bottom - panel->top) * 2.0f);
        viewport->vp.vscale[2] = SELECTION_VIEWPORT_DEPTH;
        viewport->vp.vscale[3] = 0;
        viewport->vp.vtrans[0] = (s16)((panel->left + panel->right) * 2.0f);
        viewport->vp.vtrans[1] = (s16)((panel->top + panel->bottom) * 2.0f);
        viewport->vp.vtrans[2] = SELECTION_VIEWPORT_DEPTH;
        viewport->vp.vtrans[3] = 0;
        gSPViewport(g_pGraphicsCommandWriteCursor++, viewport);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      SELECT_MAX(left + PREVIEW_PANEL_INSET, 0),
                      SELECT_MAX(top + PREVIEW_PANEL_INSET, 0),
                      SELECT_MIN(right, PREVIEW_SCREEN_WIDTH),
                      SELECT_MIN(bottom, PREVIEW_SCREEN_HEIGHT));
        DrawMenuBackgroundOverlayTexture(panel->opacity / SELECTION_BACKGROUND_OPACITY_DIVISOR);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
        if (panel->displayedVehicle >= 0) {
            if (panel->previewOpacity > 0) {
                scanMode = PREVIEW_SCAN_NONE;
                if (panel->state != SELECT_PANEL_READY && !panel->controlsOpen) {
                    if (panel->previewOpacity < SELECTION_OPACITY_MAX) {
                        scanMode =
                            panel->displayedVehicle != panel->profile->identity.vehicleIndex ?
                                PREVIEW_SCAN_POSITIVE_ROTATION :
                                PREVIEW_SCAN_NEGATIVE_ROTATION;
                    } else {
                        scanMode = PREVIEW_SCAN_REPEATING;
                    }
                }
                RenderVehicleSelectionModelPreview(
                    g_apVehicleSelectionModels[panel->displayedVehicle],
                    &panel->lights[g_nViewportMatrixBank],
                    panel->previewOpacity,
                    panel->previewTicks,
                    panel->roll,
                    panel->pitch,
                    panel->yaw,
                    (panel->left + panel->right) * SELECTION_PANEL_CENTER_SCALE,
                    (panel->top + panel->bottom) * SELECTION_PANEL_CENTER_SCALE,
                    0.0f,
                    (panel->right - panel->left + panel->bottom - panel->top) *
                        SELECTION_PANEL_MODEL_SCALE,
                    left,
                    right,
                    top,
                    bottom,
                    scanMode);
            }
            if (panel->statisticsOpacity > 0) {
                DrawVehicleSelectionStatistics(panel->displayedVehicle,
                                               panel->statistics,
                                               left,
                                               right,
                                               top,
                                               bottom,
                                               panel->opacity * panel->statisticsOpacity /
                                                   SELECTION_OPACITY_MAX,
                                               panel->profile->identity.vehicleIndex);
            }
            if (panel->controlsOpacity > 0) {
                DrawVehicleSelectionControllerSettings(panel,
                                                       centerX,
                                                       centerY,
                                                       panel->opacity * panel->controlsOpacity /
                                                           SELECTION_OPACITY_MAX);
            }
        }
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        if (panel->statisticsOpacity > SELECTION_NAME_FADE_THRESHOLD) {
            nameX = SELECT_MAX(left + SELECTION_NAME_INSET, SELECTION_NAME_MINIMUM_X);
            nameY = SELECT_MAX(top + SELECTION_NAME_INSET, SELECTION_NAME_MINIMUM_Y);
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szSelectionPanelNameFormat,
                FONT_ALIGN_LEFT,
                nameX,
                nameY,
                SELECTION_TEXT_REGION_WIDTH,
                SELECTION_TEXT_REGION_HEIGHT,
                SELECTION_NAME_FONT_HEIGHT,
                SELECTION_TEXT_WHITE,
                panel->opacity *
                    (panel->statisticsOpacity * SELECTION_NAME_FADE_MULTIPLIER /
                         SELECTION_NAME_FADE_DIVISOR -
                     SELECTION_NAME_FADE_OFFSET) /
                    SELECTION_OPACITY_MAX,
                panel->profile->identity.name);
        }
        if (panel->readyOpacity > 0) {
            readyText = ResolveLocalizedMenuText(SELECTION_READY_PROMPT_TEXT_ID);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szSelectionPanelReadyFormat,
                                      FONT_ALIGN_CENTER,
                                      centerX,
                                      centerY - SELECTION_NAME_INSET,
                                      SELECTION_TEXT_REGION_WIDTH,
                                      SELECTION_READY_TEXT_WIDTH,
                                      SELECTION_READY_TEXT_HEIGHT,
                                      SELECTION_TEXT_WHITE,
                                      panel->opacity * panel->readyOpacity / SELECTION_OPACITY_MAX,
                                      readyText);
        }
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      0,
                      0,
                      PREVIEW_SCREEN_WIDTH,
                      PREVIEW_SCREEN_HEIGHT);
        gDPSetFillColor(g_pGraphicsCommandWriteCursor++, SELECTION_PANEL_BORDER_COLOR);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_NOOP, G_RM_NOOP2);
        gDPFillRectangle(g_pGraphicsCommandWriteCursor++, left, top, right, top);
        gDPFillRectangle(g_pGraphicsCommandWriteCursor++, left, bottom, right, bottom);
        gDPFillRectangle(g_pGraphicsCommandWriteCursor++, left, top, left, bottom);
        gDPFillRectangle(g_pGraphicsCommandWriteCursor++, right, top, right, bottom);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    }
}
