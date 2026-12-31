#include "n64/frontend/artworkwidget.h"

#include "n64/frontend/gameoptions.h"
#include "n64/frontend/wavingpanelmesh.h"
#include "n64/libultra/include/gu.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertiles.h"

s32 HandleWavingArtworkMenuWidget(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    WavingArtworkPanel *artwork;
    u16 handle;
    MenuGraphicsFrame *frame;
    Mtx *matrix;

    switch ((u32)event) {
    case ARTWORK_WIDGET_INITIALISE:
        handle = AllocateMovableResourceHandle(sizeof(WavingArtworkPanel));
        artwork = GetResourceHandlePointer(handle);
        InitializeWavingArtworkPanel(artwork, 0, 0, 0);
        artwork->phaseRate = ARTWORK_WIDGET_PHASE_RATE;
        artwork->displacementScale = ARTWORK_WIDGET_DISPLACEMENT_SCALE;
        artwork->phaseVariationRate = ARTWORK_WIDGET_VARIATION_RATE;
        entries[index].display.resourceHandle = handle;
        entries[index].content.artwork = artwork;
        entries[index].value.index = 0;
        entries[index].fade.choiceFade = ARTWORK_WIDGET_FULL_OPACITY;
        entries[index].transition.pendingChoice = 0;
        entries[index].option.choiceCount = 0;
        break;
    case ARTWORK_WIDGET_RELEASE:
        handle = entries[index].display.resourceHandle;
        ReleaseWavingArtworkResources(entries[index].content.artwork);
        FreeMovableResourceHandle(handle);
        break;
    case ARTWORK_WIDGET_UPDATE:
        UpdateWavingPanelOscillators(entries[index].content.artwork);
        break;
    case ARTWORK_WIDGET_RENDER: {
        void *texture;

        artwork = entries[index].content.artwork;
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_sMenuPerspectiveViewProjection,
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
        frame = g_pMenuGraphicsFrame;
        matrix = &frame->matrices[frame->matrixCount++];
        guPosition((u32 *)matrix,
                   ARTWORK_WIDGET_TILT,
                   ARTWORK_WIDGET_TILT,
                   0,
                   ARTWORK_WIDGET_PANEL_SCALE,
                   ARTWORK_WIDGET_TRANSLATION,
                   ARTWORK_WIDGET_TRANSLATION,
                   0);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        texture = GetResourceHandlePointer(g_wGameOptionsLanguageTextureHandle);
        SelectWavingPanelTexture(
            artwork,
            texture,
            g_anGameOptionsLocalizedValues[entries[index].value.index *
                                           ARTWORK_WIDGET_LOCALIZED_VALUE_STRIDE]);
        RenderWavingPanelMesh(
            artwork,
            (u16)(entries[index].fade.choiceFade / ARTWORK_WIDGET_OPACITY_DIVISOR),
            0,
            0,
            0);
        frame = g_pMenuGraphicsFrame;
        matrix = &frame->matrices[frame->matrixCount++];
        guScale((u32 *)matrix,
                ARTWORK_WIDGET_GEOMETRY_SCALE,
                ARTWORK_WIDGET_GEOMETRY_SCALE,
                ARTWORK_WIDGET_GEOMETRY_SCALE);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                         ARTWORK_WIDGET_RENDER_MODE(1),
                         ARTWORK_WIDGET_RENDER_MODE(2));
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                          ARTWORK_WIDGET_PRIMITIVE_SHADE,
                          ARTWORK_WIDGET_PRIMITIVE_SHADE);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        ARTWORK_WIDGET_FULL_OPACITY,
                        ARTWORK_WIDGET_FULL_OPACITY,
                        ARTWORK_WIDGET_FULL_OPACITY,
                        ARTWORK_WIDGET_GEOMETRY_OPACITY);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adGameOptionsArtworkGeometry);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  osVirtualToPhysical(&g_adMenuOrthographicProjection),
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  osVirtualToPhysical(&g_sMenuIdentityMatrix),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        break;
    }
    }
    return 0;
}
