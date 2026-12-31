#include "n64/frontend/cheatlabel.h"

#include "common/widestring.h"
#include "n64/graphics/raceviewport.h"
#include "n64/libultra/include/gu.h"
#include "n64/resource/localization.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/animationtransform.h"
#include "n64/text/font.h"

enum {
    CHEAT_LABEL_NAME_CAPACITY = 16,
    CHEAT_LABEL_TEXT_ID = 203,
    CHEAT_LABEL_FONT_HEIGHT = 16,
    CHEAT_LABEL_REGION_Y = -24,
    CHEAT_LABEL_REGION_WIDTH = 1,
    CHEAT_LABEL_REGION_HEIGHT = 32,
    CHEAT_LABEL_FULL_TEXTURE_SCALE = 0xffff,
    CHEAT_LABEL_RESTORED_TEXTURE_SCALE = 0x8000
};

#define CHEAT_LABEL_PITCH 90.0f
#define CHEAT_LABEL_YAW 180.0f
#define CHEAT_LABEL_SCALE 1.2f
#define CHEAT_LABEL_PRIMARY_COLOR 0xffffe0c0U
#define CHEAT_LABEL_SECONDARY_COLOR 0xff404040U

void RenderAnimatedCheatCodeLabel(SceneAnimationSlot *slot) {
    u16 name[CHEAT_LABEL_NAME_CAPACITY];
    s32 character;
    const u16 *text;
    Mtx *matrix = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];

    if (ApplySceneAnimationModelTransform(slot)) {
        guPosition((u32 *)matrix,
                   0.0f,
                   CHEAT_LABEL_PITCH,
                   CHEAT_LABEL_YAW,
                   CHEAT_LABEL_SCALE,
                   0.0f,
                   0.0f,
                   0.0f);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
        gSPTexture(g_pGraphicsCommandWriteCursor++,
                   CHEAT_LABEL_FULL_TEXTURE_SCALE,
                   CHEAT_LABEL_FULL_TEXTURE_SCALE,
                   0,
                   G_TX_RENDERTILE,
                   G_ON);
        gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++,
                             G_CULL_FRONT | G_CULL_BACK | G_FOG | G_LIGHTING);
        for (character = 0; g_adCheatCodeNames[g_nSceneAnimationCheatCodeIndex][character];
             character++) {
            name[character] = (u8)g_adCheatCodeNames[g_nSceneAnimationCheatCodeIndex][character];
        }
        name[character] = 0;
        text = SubstituteOneWideStringArgument(ResolveLocalizedMenuText(CHEAT_LABEL_TEXT_ID), name);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szCheatCodeLabelFormat,
                                  FONT_ALIGN_CENTER,
                                  CHEAT_LABEL_FONT_HEIGHT,
                                  CHEAT_LABEL_PRIMARY_COLOR,
                                  CHEAT_LABEL_SECONDARY_COLOR,
                                  0,
                                  CHEAT_LABEL_REGION_Y,
                                  CHEAT_LABEL_REGION_WIDTH,
                                  CHEAT_LABEL_REGION_HEIGHT,
                                  text);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
        gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK | G_FOG | G_LIGHTING);
        gSPTexture(g_pGraphicsCommandWriteCursor++,
                   CHEAT_LABEL_RESTORED_TEXTURE_SCALE,
                   CHEAT_LABEL_RESTORED_TEXTURE_SCALE,
                   0,
                   G_TX_RENDERTILE,
                   G_ON);
    }
}
