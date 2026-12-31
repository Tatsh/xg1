#include "n64/tournament/bracketbackground.h"

#include "common/libultra/include/math.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/libultra/include/gu.h"
#include "n64/results/postraceresults.h"
#include "n64/tournament/tournamentbracket.h"

#define BRACKET_FIELD_OF_VIEW 33.0f
#define BRACKET_ASPECT (4.0f / 3.0f)
#define BRACKET_EYE_Z (-406.0f)
#define BRACKET_MODEL_ROLL 180.0f
#define BRACKET_REFLECTION_EYE_Y 60.0f
#define BRACKET_BLACK_OPAQUE 0, 0, 0, 0, 0, 0, 0, 1
#define BRACKET_LIT_TEXTURE TEXEL0, 0, SHADE, 0, 0, 0, 0, PRIMITIVE
#define BRACKET_DEPTH_MODE(cycle)                                                                  \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL |                                 \
     GBL_c##cycle(G_BL_CLR_MEM, G_BL_0, G_BL_CLR_MEM, G_BL_1))
#define BRACKET_DECAL_MODE                                                                         \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_DEC | FORCE_BL |                    \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

enum { BRACKET_LIGHT_COUNT = 2, BRACKET_PRIMITIVE_ALPHA = 64, BRACKET_TEXTURE_SCALE = 65535 };

void RenderTournamentBracketBackgroundModel(void) {
    Mtx view, perspective, reflection;
    u16 normalization;
    MenuGraphicsFrame *frame;
    Mtx *modelview;
    Mtx *viewProjection;
    f32 centerY;
    f32 eyeZ;
    f32 upY;

    frame = g_pMenuGraphicsFrame;
    modelview = &frame->matrices[frame->matrixCount++];
    viewProjection = &frame->matrices[frame->matrixCount++];
    guPerspective((u32 *)&perspective,
                  &normalization,
                  BRACKET_FIELD_OF_VIEW,
                  BRACKET_ASPECT,
                  g_flTournamentBracketCenterX,
                  g_flTournamentBracketFarPlane,
                  g_flTournamentBracketProjectionScale);
    centerY = g_flTournamentBracketCenterY;
    eyeZ = BRACKET_EYE_Z;
    upY = g_flTournamentBracketUpY;
    guLookAt((u32 *)&view,
             g_flTournamentBracketCenterX,
             centerY,
             eyeZ,
             g_flTournamentBracketCenterX,
             centerY,
             0,
             0,
             upY,
             0);
    guMtxCatL((u32 *)&view, (u32 *)&perspective, (u32 *)viewProjection);
    guPosition((u32 *)modelview,
               BRACKET_MODEL_ROLL,
               (f32)g_nMenuWorkerFrameCounter * g_dTournamentBracketSpinRate,
               sinf((f32)g_nMenuWorkerFrameCounter * g_dTournamentBracketSwayRate) *
                   g_dTournamentBracketSwayAmplitude,
               g_flTournamentBracketModelScale,
               g_flTournamentBracketCenterX,
               g_flTournamentBracketModelY,
               0);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              viewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, modelview, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, normalization);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, BRACKET_DEPTH_MODE(1), BRACKET_DEPTH_MODE(2));
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, BRACKET_BLACK_OPAQUE, BRACKET_BLACK_OPAQUE);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_pTournamentBracketBackgroundModel);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_LIGHTING | G_CULL_BACK);
    gSPNumLights(g_pGraphicsCommandWriteCursor++, BRACKET_LIGHT_COUNT);
    gSPLight(g_pGraphicsCommandWriteCursor++, &g_adTournamentBracketBackgroundLights.l[0], 1);
    gSPLight(g_pGraphicsCommandWriteCursor++, &g_adTournamentBracketBackgroundLights.l[1], 2);
    gSPLight(g_pGraphicsCommandWriteCursor++, &g_adTournamentBracketBackgroundLights.a, 3);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, BRACKET_DECAL_MODE, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, BRACKET_LIT_TEXTURE, BRACKET_LIT_TEXTURE);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 255, 255, 255, BRACKET_PRIMITIVE_ALPHA);
    guLookAtReflect(&reflection,
                    &g_adViewportReflections[0][0],
                    g_flTournamentBracketCenterX,
                    BRACKET_REFLECTION_EYE_Y,
                    eyeZ,
                    0,
                    0,
                    0,
                    0,
                    upY,
                    0);
    gSPLookAt(g_pGraphicsCommandWriteCursor++, &g_adViewportReflections[0][0]);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_pTournamentBracketBackgroundModel);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               BRACKET_TEXTURE_SCALE,
               BRACKET_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_LIGHTING);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adMenuOrthographicProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuIdentityMatrix,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
}
