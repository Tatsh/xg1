#include "n64/drafts/proceduraltexture.h"

void UpdateProceduralMenuTexture(void) {
    ProceduralMenuBackground *background;
    u8 *pixels;
    s32 rowFirst, rowSecond, rowThird, columnFirst, columnSecond, columnThird;
    s32 rowValue, x, y, i;
    u8 value;
    f32 scale;

    background = GetResourceHandlePointer(g_wProceduralMenuBackgroundHandle);
    if (background->plasmaEnabled) {
        rowFirst = (background->rowPhase[0] * background->plasmaPhaseScale) >>
                   MENU_PLASMA_PHASE_SCALE_SHIFT;
        rowSecond = (background->rowPhase[1] * background->plasmaPhaseScale) >>
                    MENU_PLASMA_PHASE_SCALE_SHIFT;
        rowThird = (background->rowPhase[2] * background->plasmaPhaseScale) >>
                   MENU_PLASMA_PHASE_SCALE_SHIFT;
        pixels = &background->textures[g_nViewportMatrixBank].pixels[0][0];
        for (y = 0; y < PROCEDURAL_MENU_TEXTURE_HEIGHT; y++) {
            columnFirst = (background->columnPhase[0] * background->plasmaPhaseScale) >>
                          MENU_PLASMA_PHASE_SCALE_SHIFT;
            columnSecond = (background->columnPhase[1] * background->plasmaPhaseScale) >>
                           MENU_PLASMA_PHASE_SCALE_SHIFT;
            columnThird = (background->columnPhase[2] * background->plasmaPhaseScale) >>
                          MENU_PLASMA_PHASE_SCALE_SHIFT;
            rowValue = g_pProceduralMenuWaveTable[(rowFirst >> MENU_PLASMA_TABLE_SHIFT) &
                                                  MENU_PLASMA_TABLE_MASK] +
                       g_pProceduralMenuWaveTable[(rowSecond >> MENU_PLASMA_TABLE_SHIFT) &
                                                  MENU_PLASMA_TABLE_MASK] +
                       g_pProceduralMenuWaveTable[(rowThird >> MENU_PLASMA_TABLE_SHIFT) &
                                                  MENU_PLASMA_TABLE_MASK];
            for (x = 0; x < PROCEDURAL_MENU_TEXTURE_WIDTH; x++) {
                *pixels = (g_pProceduralMenuWaveTable[(columnFirst >> MENU_PLASMA_TABLE_SHIFT) &
                                                      MENU_PLASMA_TABLE_MASK] +
                           g_pProceduralMenuWaveTable[(columnSecond >> MENU_PLASMA_TABLE_SHIFT) &
                                                      MENU_PLASMA_TABLE_MASK] +
                           g_pProceduralMenuWaveTable[(columnThird >> MENU_PLASMA_TABLE_SHIFT) &
                                                      MENU_PLASMA_TABLE_MASK] +
                           rowValue) /
                              MENU_PLASMA_COLOR_DIVISOR -
                          MENU_PLASMA_COLOR_BIAS;
                pixels++;
                columnFirst += MENU_PLASMA_COLUMN_STEP_FIRST;
                columnSecond += MENU_PLASMA_COLUMN_STEP_SECOND;
                columnThird += MENU_PLASMA_COLUMN_STEP_THIRD;
            }
            rowFirst += MENU_PLASMA_ROW_STEP_FIRST;
            rowSecond += MENU_PLASMA_ROW_STEP_SECOND;
            rowThird += MENU_PLASMA_ROW_STEP_THIRD;
        }
    } else {
        for (i = 0; i < (s32)sizeof(ProceduralMenuTexture); i++) {
            (&background->textures[g_nViewportMatrixBank].pixels[0][0])[i] =
                (&background->textures[1 - g_nViewportMatrixBank].pixels[0][0])[i];
        }
        for (i = sizeof(background->scratchPixels) - 1; i >= 0; i--) {
            ((u8 *)background->scratchPixels)[i] = 0;
        }
        scale = g_flProceduralMenuFirstTriangleScale;
        RasterizeAnimatedTriangleToTexture(
            &background->textures[g_nViewportMatrixBank].pixels[0][0],
            PROCEDURAL_MENU_TEXTURE_WIDTH,
            PROCEDURAL_MENU_TEXTURE_HEIGHT,
            &background->triangles[0],
            scale);
        RasterizeAnimatedTriangleToTexture(&background->scratchPixels[0][0],
                                           PROCEDURAL_MENU_SCRATCH_WIDTH,
                                           PROCEDURAL_MENU_SCRATCH_HEIGHT,
                                           &background->triangles[1],
                                           scale);
        for (x = 0; x < PROCEDURAL_MENU_SCRATCH_WIDTH; x++) {
            for (y = 0; y < PROCEDURAL_MENU_SCRATCH_HEIGHT; y++) {
                value = background->scratchPixels[y][x];
                if (value) {
                    (&background->textures[g_nViewportMatrixBank]
                          .pixels[0][0])[y * PROCEDURAL_MENU_TEXTURE_WIDTH + x] = value;
                    (&background->textures[g_nViewportMatrixBank]
                          .pixels[0][0])[y * PROCEDURAL_MENU_TEXTURE_WIDTH +
                                         (PROCEDURAL_MENU_TEXTURE_WIDTH - 1) - x] = value;
                    (&background->textures[g_nViewportMatrixBank]
                          .pixels[0][0])[(PROCEDURAL_MENU_TEXTURE_HEIGHT - 1 - y) *
                                             PROCEDURAL_MENU_TEXTURE_WIDTH +
                                         x] = value;
                    (&background->textures[g_nViewportMatrixBank]
                          .pixels[0][0])[(PROCEDURAL_MENU_TEXTURE_HEIGHT - 1 - y) *
                                             PROCEDURAL_MENU_TEXTURE_WIDTH +
                                         (PROCEDURAL_MENU_TEXTURE_WIDTH - 1) - x] = value;
                }
            }
        }
        RasterizeAnimatedTriangleToTexture(
            &background->textures[g_nViewportMatrixBank].pixels[0][0],
            PROCEDURAL_MENU_TEXTURE_WIDTH,
            PROCEDURAL_MENU_TEXTURE_HEIGHT,
            &background->triangles[2],
            g_flProceduralMenuFinalTriangleScale);
    }
}
