#ifndef XG1_RACEHUD_DRAFT_H
#define XG1_RACEHUD_DRAFT_H

#include "n64/drafts/racecountdown.h"
#include "postraceresults.h"
#include "presentation.h"
#include "raceviewport.h"

/** @ghidraAddress USA: 0x80175fd8 */
extern s32 g_nHudViewportIndex;
/** @ghidraAddress USA: 0x8016f20c */
extern SceneMatrixPair *g_pExtraViewportMatrixBuffer;
/** @ghidraAddress USA: 0x80163128 */
extern s32 g_nSavedSceneMatrixCount;
/** @ghidraAddress USA: 0x800970b8 */
extern Vp g_sRaceHudFullViewport;
/** @ghidraAddress USA: 0x800971d8 */
extern Gfx g_adHudFullViewportSetup[7];
/** @ghidraAddress USA: 0x80097210 */
extern Gfx g_adHudWideUpperSetup[7];
/** @ghidraAddress USA: 0x80097248 */
extern Gfx g_adHudWideLowerSetup[7];
/** @ghidraAddress USA: 0x80097280 */
extern Gfx g_adHudTallLeftSetup[7];
/** @ghidraAddress USA: 0x800972b8 */
extern Gfx g_adHudTallRightSetup[7];
/** @ghidraAddress USA: 0x800972f0 */
extern Gfx g_adHudUpperLeftSetup[7];
/** @ghidraAddress USA: 0x80097328 */
extern Gfx g_adHudUpperRightSetup[7];
/** @ghidraAddress USA: 0x80097360 */
extern Gfx g_adHudLowerLeftSetup[7];
/** @ghidraAddress USA: 0x80097398 */
extern Gfx g_adHudLowerRightSetup[7];
/** @ghidraAddress USA: 0x8004c49c */
extern const f32 g_flHudWideSplitScale;
/** @ghidraAddress USA: 0x8004c4a0 */
extern const f32 g_flHudTallSplitScale;

/**
 * @stub
 * @ghidraAddress USA: 0x800bfea0
 */
void RenderFullViewportRaceHud(RacerPhysicsStateCandidate *racer,
                               RaceViewportRectangleCandidate *viewport,
                               RaceViewportCameraCandidate *camera,
                               f32 scale);
/** @ghidraAddress USA: 0x800c06e4 */
void RenderWideSplitRaceHud(RacerPhysicsStateCandidate *racer,
                            RaceViewportRectangleCandidate *viewport,
                            RaceViewportCameraCandidate *camera,
                            f32 scale,
                            s32 yOffset);
/** @ghidraAddress USA: 0x800c0e14 */
void RenderTallSplitRaceHud(RacerPhysicsStateCandidate *racer,
                            RaceViewportRectangleCandidate *viewport,
                            RaceViewportCameraCandidate *camera,
                            f32 scale,
                            s32 xOffset);
/**
 * @stub
 * @ghidraAddress USA: 0x800c1c14
 */
void DrawTextRaceHudAndOverlays(RacerPhysicsStateCandidate *racer,
                                RaceViewportRectangleCandidate *viewport,
                                RaceViewportCameraCandidate *camera,
                                f32 scale,
                                s32 xOffset,
                                s32 yOffset);
/** @ghidraAddress USA: 0x8006a7f4 */
void DrawFourViewportDividers(void);
/** @ghidraAddress USA: 0x8006a8bc */
void MaskUnusedLowerRightViewport(void);
/** @ghidraAddress USA: 0x8006aa68 */
void DrawHorizontalSplitAndLowerDivider(void);
/** @ghidraAddress USA: 0x8006a99c */
void DrawVerticalSplitAndRightDivider(void);

enum { HUD_DIVIDER_BLACK_RGBA16 = 0x00010001 };

/**
 * Update racer lighting, render the active viewports and draw the HUD overlays.
 * @ghidraAddress USA: 0x8006dc64
 */
void RenderRaceHudForViewportLayout(void);

#endif
