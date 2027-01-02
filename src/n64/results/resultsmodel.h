#ifndef XG1_RESULTSMODEL_H
#define XG1_RESULTSMODEL_H

/**
 * @file
 * The rotating vehicle or roller model beside the post-race results, and its state.
 */

#include "n64/frontend/vehiclepreview.h"
#include "n64/results/postraceresults.h"

/** Runtime feature flags restored from the save.
 * @ghidraAddress USA: 0x80095f6c
 */
extern u32 g_dwSavedRuntimeFeatureFlags;
/** Directional and ambient lights for the results preview.
 * @ghidraAddress USA: 0x8010d2d8
 */
extern Lights1 g_sResultsModelLights;

/** Text colour command for the results rows.
 * @ghidraAddress USA: 0x8009e748
 */
extern const char g_szResultsColorFormat[];

/**
 * Draw the rotating vehicle or the roller on the post-race results screen.
 * @ghidraAddress USA: 0x800eb970
 */
void RenderRotatingResultsModelPreview(void);

#endif
