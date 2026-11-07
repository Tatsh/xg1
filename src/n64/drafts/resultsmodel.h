#ifndef XG1_RESULTSMODEL_DRAFT_H
#define XG1_RESULTSMODEL_DRAFT_H

#include "postraceresults.h"
#include "vehiclepreview.h"

enum {
    RESULTS_MODEL_ROLLER_CHEAT = 1,
    RESULTS_MODEL_ROTATION_PERIOD = 1440,
    RESULTS_ROLLER_ROLL_PERIOD = 1080,
    RESULTS_ROLLER_PITCH_PERIOD = 720,
    RESULTS_ROLLER_YAW_PERIOD = 1800,
    RESULTS_MODEL_ROW_OFFSET = 8,
    RESULTS_MODEL_CENTER_Y = 160,
    RESULTS_ROLLER_CENTER_Y = 136,
    RESULTS_MODEL_MAXIMUM_ALPHA = 64
};

#define RESULTS_MODEL_FAR_PLANE 2000.0f
#define RESULTS_MODEL_NEAR_PLANE 160.0f
#define RESULTS_MODEL_ROTATION_STEP 0.25
#define RESULTS_MODEL_SCALE_PER_RACER 0.1
#define RESULTS_MODEL_INITIAL_SCALE 1.5
#define RESULTS_ROLLER_ROLL_STEP (1.0 / 3.0)
#define RESULTS_ROLLER_PITCH_STEP 0.5
#define RESULTS_ROLLER_YAW_STEP 0.2
#define RESULTS_ROLLER_SCALE 0.05
#define RESULTS_MODEL_CC_TEXTURE 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0
#define RESULTS_MODEL_OPAQUE_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL |                                 \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))
#define RESULTS_MODEL_ROLLER_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |                                               \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))
#define RESULTS_MODEL_DEPTH_RENDER_MODE                                                            \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL |                                 \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_MEM, G_BL_0, G_BL_CLR_MEM, G_BL_1))

/** @ghidraAddress USA: 0x80095f6c */
extern u32 g_dwSavedRuntimeFeatureFlags;
/** @ghidraAddress USA: 0x8010d2d8 */
extern Lights1 g_sResultsModelLights;

#endif
