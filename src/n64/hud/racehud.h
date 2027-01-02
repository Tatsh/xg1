#ifndef XG1_N64_RACEHUD_H
#define XG1_N64_RACEHUD_H

/**
 * @file
 * Per-layout rendering of the race viewports and their HUDs: the viewport setup display lists,
 * the split-screen HUD routines, the dividers, and the state shared across viewports.
 */

#include "n64/graphics/raceviewportcamera.h"
#include "n64/hud/racecountdown.h"
#include "n64/results/postraceresults.h"
#include "n64/results/presentation.h"

/**
 * Zero-based index of the viewport whose HUD is drawn. The gauges and the pickup queue use it
 * to select their palette banks.
 *
 * @ghidraAddress USA: 0x80175fd8
 */
extern s32 g_nHudViewportIndex;
/**
 * Scene matrix buffer for the third and later viewports of the three-view and four-view layouts.
 *
 * @ghidraAddress USA: 0x8016f20c
 */
extern SceneMatrixPair *g_pExtraViewportMatrixBuffer;
/**
 * Scene matrix count of the first two viewports, saved before the extra matrix buffer is
 * selected and restored after the last viewport.
 *
 * @ghidraAddress USA: 0x80163128
 */
extern s32 g_nSavedSceneMatrixCount;
/**
 * Full-screen viewport of 320 by 240 pixels selected before each HUD is drawn.
 *
 * @ghidraAddress USA: 0x800970b8
 */
extern Vp g_sRaceHudFullViewport;
/**
 * Viewport, scissor, and clip-ratio commands for the full screen.
 *
 * @ghidraAddress USA: 0x800971d8
 */
extern Gfx g_adHudFullViewportSetup[7];
/**
 * Viewport, scissor, and clip-ratio commands for the upper view of a horizontal split.
 *
 * @ghidraAddress USA: 0x80097210
 */
extern Gfx g_adHudWideUpperSetup[7];
/**
 * Viewport, scissor, and clip-ratio commands for the lower view of a horizontal split.
 *
 * @ghidraAddress USA: 0x80097248
 */
extern Gfx g_adHudWideLowerSetup[7];
/**
 * Viewport, scissor, and clip-ratio commands for the left view of a vertical split.
 *
 * @ghidraAddress USA: 0x80097280
 */
extern Gfx g_adHudTallLeftSetup[7];
/**
 * Viewport, scissor, and clip-ratio commands for the right view of a vertical split.
 *
 * @ghidraAddress USA: 0x800972b8
 */
extern Gfx g_adHudTallRightSetup[7];
/**
 * Viewport, scissor, and clip-ratio commands for the upper-left quarter of the screen.
 *
 * @ghidraAddress USA: 0x800972f0
 */
extern Gfx g_adHudUpperLeftSetup[7];
/**
 * Viewport, scissor, and clip-ratio commands for the upper-right quarter of the screen.
 *
 * @ghidraAddress USA: 0x80097328
 */
extern Gfx g_adHudUpperRightSetup[7];
/**
 * Viewport, scissor, and clip-ratio commands for the lower-left quarter of the screen.
 *
 * @ghidraAddress USA: 0x80097360
 */
extern Gfx g_adHudLowerLeftSetup[7];
/**
 * Viewport, scissor, and clip-ratio commands for the lower-right quarter of the screen.
 *
 * @ghidraAddress USA: 0x80097398
 */
extern Gfx g_adHudLowerRightSetup[7];
/**
 * Scene scale of the lower view and far-clip scale of the upper HUD in the two-view horizontal
 * layout. The ROM value is 1.0.
 *
 * @ghidraAddress USA: 0x8004c49c
 */
extern const f32 g_flHudWideSplitScale;
/**
 * Scene scale of the right view and far-clip scale of the left HUD in the two-view vertical
 * layout. The ROM value is 1.0.
 *
 * @ghidraAddress USA: 0x8004c4a0
 */
extern const f32 g_flHudTallSplitScale;

/**
 * Draw the HUD of a full-width half-height viewport. Attract mode skips the HUD, and an
 * eliminated racer draws only the centred game-over message when finish detection is disabled
 * and at least three local players race. Steering disruption shakes every element.
 *
 * @param racer Racer whose state the HUD reports; its record notification counter decrements.
 * @param viewport Screen rectangle of the viewport in pixels.
 * @param camera Camera that supplies the far clip distance for the HUD projection.
 * @param scale Multiplier applied to the camera far clip distance.
 * @param yOffset Vertical displacement of every element in pixels.
 * @pre The display-list cursor and the HUD textures are initialised.
 * @ghidraAddress USA: 0x800c06e4
 */
void RenderWideSplitRaceHud(RacerPhysicsStateCandidate *racer,
                            RaceViewportRectangleCandidate *viewport,
                            RaceViewportCameraCandidate *camera,
                            f32 scale,
                            s32 yOffset);
/**
 * Draw the HUD of a half-width full-height viewport, with a vertical progress strip. Attract
 * mode skips the HUD, and an eliminated racer draws only the centred game-over message when
 * finish detection is disabled and at least three local players race.
 *
 * @param racer Racer whose state the HUD reports; its record notification counter decrements.
 * @param viewport Screen rectangle of the viewport in pixels.
 * @param camera Camera that supplies the far clip distance for the HUD projection.
 * @param scale Multiplier applied to the camera far clip distance.
 * @param xOffset Horizontal displacement of every element in pixels.
 * @pre The display-list cursor and the HUD textures are initialised.
 * @ghidraAddress USA: 0x800c0e14
 */
void RenderTallSplitRaceHud(RacerPhysicsStateCandidate *racer,
                            RaceViewportRectangleCandidate *viewport,
                            RaceViewportCameraCandidate *camera,
                            f32 scale,
                            s32 xOffset);
/**
 * Draw the text HUD of a quarter-screen viewport: race position, pickup count, lap, clock or
 * score, speed, health, energy, lap notices, the weapon model, and the radar or the off-screen
 * markers. First place pulses in size and colour with the simulation tick.
 *
 * @param racer Racer whose state the HUD reports.
 * @param viewport Screen rectangle of the viewport in pixels.
 * @param camera Camera for the radar and the off-screen markers.
 * @param scale Unused by the routine.
 * @param xOffset Horizontal displacement of every element in pixels.
 * @param yOffset Vertical displacement of every element in pixels.
 * @pre Font state, the display-list cursor, and the HUD textures are initialised.
 * @ghidraAddress USA: 0x800c1c14
 */
void DrawTextRaceHudAndOverlays(RacerPhysicsStateCandidate *racer,
                                RaceViewportRectangleCandidate *viewport,
                                RaceViewportCameraCandidate *camera,
                                f32 scale,
                                s32 xOffset,
                                s32 yOffset);
/**
 * Fill the black horizontal and vertical dividers between four quarter-screen views.
 *
 * @ghidraAddress USA: 0x8006a7f4
 */
void DrawFourViewportDividers(void);
/**
 * Fill the dividers beside the upper-left view and the unused lower-right quarter in black.
 *
 * @ghidraAddress USA: 0x8006a8bc
 */
void MaskUnusedLowerRightViewport(void);
/**
 * Fill the full-width horizontal divider and the vertical divider between the two lower views.
 *
 * @ghidraAddress USA: 0x8006aa68
 */
void DrawHorizontalSplitAndLowerDivider(void);
/**
 * Fill the full-height vertical divider and the horizontal divider between the two right views.
 *
 * @ghidraAddress USA: 0x8006a99c
 */
void DrawVerticalSplitAndRightDivider(void);

/** Fill colour of the split-screen dividers. */
enum {
    HUD_DIVIDER_BLACK_RGBA16 = 0x00010001 /*!< Two opaque black RGBA5551 pixels. */
};

/**
 * Update racer lighting, render the active viewports, and draw the HUD overlays.
 *
 * @ghidraAddress USA: 0x8006dc64
 */
void RenderRaceHudForViewportLayout(void);

#endif
