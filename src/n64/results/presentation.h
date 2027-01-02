#ifndef XG1_PRESENTATION_H
#define XG1_PRESENTATION_H

/**
 * @file
 * The result outcome and notification presentations, the scene-presentation text line, and
 * the render frame counter.
 */

#include "n64/frontend/menu.h"
#include "ultratypes.h"

/** Styled-text command string for one scene-presentation line: shadow, region,
 * font height, RGB colour, then byte text.
 * @ghidraAddress USA: 0x8009ec98
 */
extern const char g_szScenePresentationTextLineFormat[];

/** Draw one byte-string line in the scene-presentation text region.
 * @param text Nonnull zero-terminated byte string to draw.
 * @param line Signed line index; each step advances twelve pixels vertically.
 * @pre The font renderer and graphics command buffer are initialised.
 * @ghidraAddress USA: 0x800f7f7c
 */
void DrawScenePresentationTextLine(const char *text, s32 line);

/**
 * Movable resource handle of the scene animation state of the outcome or notification
 * presentation.
 *
 * @ghidraAddress USA: 0x8017abd8
 */
extern u16 g_wResultPresentationStateHandle;

/**
 * Movable resource handle of the animation data of the outcome or notification presentation.
 *
 * @ghidraAddress USA: 0x8017abda
 */
extern u16 g_wResultPresentationDataHandle;

/**
 * Render frame counter, incremented once per race render and per outcome presentation frame.
 * Contact and impact effects compare it with their last rendered frame.
 *
 * @ghidraAddress USA: 0x80175f40
 */
extern u32 g_dwRaceHudRenderFrameCounter;

/** Result notification descriptor following an unlocked outcome animation.
 * Its callback table begins at USA address 0x8010d304.
 * @ghidraAddress USA: 0x8010d304
 */
extern MenuScreenDescriptor g_sResultNotificationPresentationScreen;

/** Initialise the result-outcome animation for the selected progression result.
 * Save the resource heap, load the shared result presentation, allocate animation state,
 * choose the result animation resource, and install the framebuffer clear callback.
 * @pre Heap and resource allocation succeed; the selected animation data is valid.
 * @ghidraAddress USA: 0x800ee1ec
 */
void InitializeResultOutcomePresentation(void);

/** Initialise the result notification animation and select its unlocked model.
 * Save the resource heap, load presentation assets, allocate the animation state,
 * then bind the notification animation and its framebuffer clear callback.
 * @pre Heap allocation and resource loading succeed. The animation resource is valid.
 * @ghidraAddress USA: 0x800ee540
 */
void InitializeResultNotificationPresentation(void);

/** Advance and loop the notification animation, and handle an active skip input.
 * At the final frame, seek back to frame 300 and reveal the full text. An A/B/G/Start press
 * fades the music and returns to the scene playlist. Copy the menu worker frame counter into
 * the simulation tick after either path.
 * @param input Controller states indexed by the active frontend port; unused when inactive.
 * @param active Nonzero enables skip input and transition processing.
 * @pre The animation handle resolves to a complete state and the active port is valid.
 * @ghidraAddress USA: 0x800ee6e8
 */
void UpdateResultNotificationPresentation(MenuControllerInput *input, s32 active);

/** Advance the result animation and choose the next presentation when it ends or is skipped.
 * A half-frame animation step always runs. When active, A/B/G/Start skips directly to the
 * scene playlist with an acceptance sound and music fade. Otherwise the final thirty frames
 * lead to the notification screen for an unlock, or to the playlist with a music fade.
 * Always copy the menu worker frame counter into the simulation tick after these actions.
 * @param input Controller states indexed by the active frontend port; unused when inactive.
 * @param active Nonzero enables input and transition processing.
 * @pre The animation handle resolves to a complete state, the active port is valid, and menu,
 * sound, animation, and graphics resources required by the selected path are initialised.
 * @ghidraAddress USA: 0x800ee31c
 */
void UpdateResultOutcomePresentation(MenuControllerInput *input, s32 active);

/**
 * Draw the outcome animation, restore texture, cycle, and geometry state, and advance the
 * render frame counter.
 *
 * @ghidraAddress USA: 0x800ee494
 */
void RenderResultOutcomePresentation(void);

/**
 * Release the outcome animation slots and resources, restore the heap checkpoint, and remove
 * the background renderer.
 *
 * @ghidraAddress USA: 0x800ee2b4
 */
void ReleaseResultOutcomePresentation(void);

/**
 * Release the notification animation slots and resources, restore the heap checkpoint, and
 * remove the background renderer.
 *
 * @ghidraAddress USA: 0x800ee680
 */
void ReleaseResultNotificationPresentation(void);

/**
 * Report an inactive presentation.
 *
 * @return Zero.
 * @ghidraAddress USA: 0x800f5e58
 */
int ReturnInactivePresentationStatus(void);

/**
 * Original empty update hook of the tournament screens.
 *
 * @ghidraAddress USA: 0x800f42dc
 */
void SkipTournamentBackgroundUpdate(void);

#endif
