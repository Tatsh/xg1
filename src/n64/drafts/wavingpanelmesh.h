#ifndef XG1_WAVINGPANELMESH_DRAFT_H
#define XG1_WAVINGPANELMESH_DRAFT_H

#include "wavingartwork.h"

enum {
    WAVING_PANEL_WIDTH = 320,
    WAVING_PANEL_ROW_HEIGHT = 60,
    WAVING_PANEL_HISTORY_STRIDE = 9,
    WAVING_PANEL_TEXTURE_COORDINATE_FRACTION_BITS = 5,
    WAVING_PANEL_WHITE = 255
};

#define WAVING_PANEL_MIN(a, b) ((a) < (b) ? (a) : (b))
#define WAVING_PANEL_MAX(a, b) ((a) <= (b) ? (b) : (a))
#define WAVING_PANEL_TEXTURE_COMBINE TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0
#define WAVING_PANEL_OPAQUE_MODE                                                                   \
    (AA_EN | IM_RD | ALPHA_CVG_SEL | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM) |    \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))

/** @ghidraAddress USA: 0x800fcf8c */
void RenderWavingPanelMesh(
    WavingArtworkPanel *panel, s32 opacity, s32 depthTest, s32 alternate, s32 decal);

#endif
