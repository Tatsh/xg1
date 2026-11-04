#ifndef XG1_VIEWOVERLAY_H
#define XG1_VIEWOVERLAY_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8015d7f4 */
extern u8 g_bViewportAccumulatedFlashRed;

/** @ghidraAddress USA: 0x8015d7f5 */
extern u8 g_bViewportAccumulatedFlashGreen;

/** @ghidraAddress USA: 0x8015d7f6 */
extern u8 g_bViewportAccumulatedFlashBlue;

/** @ghidraAddress USA: 0x8015d7f0 */
extern s32 g_nViewportAccumulatedFlashOpacity;

/** @ghidraAddress USA: 0x8006b184 */
void SetCameraViewOverlayColor(s32 red, s32 green, s32 blue, s32 opacity);

/** @ghidraAddress USA: 0x8006a6a0 */
void DrawHorizontalViewportDivider(void);

/** @ghidraAddress USA: 0x8006a748 */
void DrawVerticalViewportDivider(void);

/** @ghidraAddress USA: 0x8006a7f4 */
void DrawFourViewportDividers(void);

/** @ghidraAddress USA: 0x8006a8bc */
void MaskUnusedLowerRightViewport(void);

/** @ghidraAddress USA: 0x8006aa68 */
void DrawHorizontalSplitAndLowerDivider(void);

/** @ghidraAddress USA: 0x8006a99c */
void DrawVerticalSplitAndRightDivider(void);

#endif
