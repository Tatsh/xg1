#include "n64/frontend/trackselectionrender.h"

#include "n64/frontend/menuquad.h"
#include "n64/frontend/trackrecordpreview.h"
#include "n64/frontend/trackselectionupdate.h"
#include "n64/graphics/sprite.h"
#include "n64/libultra/include/gu.h"
#include "n64/resource/resource.h"

void RenderTrackSelectionMenu(void *context) {
    MenuGraphicsFrame *frame = g_pMenuGraphicsFrame;
    Mtx *matrix = &frame->matrices[frame->matrixCount++];

    RenderStandaloneSceneAnimationPlayback();
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            TRACK_MENU_UPPER_BAR_X,
                            TRACK_MENU_UPPER_BAR_Y,
                            TRACK_MENU_UPPER_BAR_WIDTH,
                            TRACK_MENU_BAR_HEIGHT,
                            0,
                            0,
                            0,
                            0,
                            TRACK_MENU_GRADIENT_WHITE,
                            TRACK_MENU_GRADIENT_WHITE,
                            0);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    guTranslate(matrix,
                0,
                (f32)((f64)g_nTrackSelectionTitleYFixed16 * g_dTrackSelectionTitleFixedToPixels),
                0);
    gSPMatrix(g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            0,
                            TRACK_MENU_TITLE_BAR_WIDTH,
                            TRACK_MENU_BAR_HEIGHT,
                            0,
                            0,
                            0,
                            TRACK_MENU_GRADIENT_WHITE,
                            0,
                            0,
                            TRACK_MENU_GRADIENT_WHITE);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    TRACK_MENU_COLOR_MAX,
                    TRACK_MENU_COLOR_MAX,
                    TRACK_MENU_COLOR_MAX,
                    TRACK_MENU_CONTROL_ALPHA);
    if (g_pFrontendScreenBeforeTransition == &g_sRaceModeSelectionScreen ||
        g_pFrontendScreenBeforeTransition == &g_sVehicleSelectionScreen) {
        RenderSpriteWithUniformScale(
            &g_pGraphicsCommandWriteCursor,
            GetResourceHandlePointer(g_wTrackSelectionControlsSpriteHandle),
            TRACK_MENU_A_BUTTON_FRAME,
            TRACK_MENU_A_BUTTON_X,
            TRACK_MENU_UPPER_CONTROL_Y,
            TRACK_MENU_SPRITE_SCALE_ONE);
        RenderSpriteWithUniformScale(
            &g_pGraphicsCommandWriteCursor,
            GetResourceHandlePointer(g_wTrackSelectionControlsSpriteHandle),
            TRACK_MENU_UP_ARROW_FRAME,
            TRACK_MENU_UP_ARROW_X,
            TRACK_MENU_UPPER_CONTROL_Y,
            TRACK_MENU_SPRITE_SCALE_ONE);
    }
    RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                 GetResourceHandlePointer(g_wTrackSelectionControlsSpriteHandle),
                                 TRACK_MENU_B_BUTTON_FRAME,
                                 TRACK_MENU_B_BUTTON_X,
                                 TRACK_MENU_LOWER_CONTROL_Y,
                                 TRACK_MENU_SPRITE_SCALE_ONE);
    RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                 GetResourceHandlePointer(g_wTrackSelectionControlsSpriteHandle),
                                 TRACK_MENU_DOWN_ARROW_FRAME,
                                 TRACK_MENU_DOWN_ARROW_X,
                                 TRACK_MENU_LOWER_CONTROL_Y,
                                 TRACK_MENU_SPRITE_SCALE_ONE);
    EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_DISABLE);
    RenderMenuEntryLayers(g_adTrackSelectionMenuEntries, context);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_MAGICSQ);
    if (g_nTrackSelectionPreviewTrack >= 0 && g_nTrackSelectionPreviewOpacity > 0) {
        DrawTrackHighScorePreview(g_nTrackSelectionPreviewTrack,
                                  g_nTrackSelectionPreviewOpacity,
                                  TRACK_MENU_INCOMING_PREVIEW);
    }
    if (g_nTrackSelectionOutgoingPreviewTrack >= 0 && g_nTrackSelectionOutgoingPreviewOpacity > 0) {
        DrawTrackHighScorePreview(g_nTrackSelectionOutgoingPreviewTrack,
                                  g_nTrackSelectionOutgoingPreviewOpacity,
                                  TRACK_MENU_OUTGOING_PREVIEW);
    }
}
