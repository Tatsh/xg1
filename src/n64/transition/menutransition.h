#ifndef XG1_N64_MENUTRANSITION_H
#define XG1_N64_MENUTRANSITION_H

/**
 * @file
 * Menu frame rendering with fades and framebuffer transitions, and the menu render setup.
 */

#include "n64/runtime/graphicsmemory.h"

/** Menu render setup dimensions, scatter selector, and fade conversion parameters. */
enum {
    MENU_TRANSITION_SETUP_COMMANDS = 26, /*!< Setup display-list extent including its terminator. */
    MENU_TRANSITION_SCATTER_EFFECT = 2,  /*!< Scatter/fade descriptor in the transition table. */
    MENU_TRANSITION_VISUAL_START = 1,    /*!< Initial captured-frame transition state. */
    MENU_TRANSITION_EMPTY_CLEAR_DELAY = 5, /*!< Render calls before empty-stack clearing. */
    MENU_TRANSITION_FADE_QUANTUM = 256,    /*!< Signed 16.16 opacity units per alpha step. */
    MENU_TRANSITION_COMPONENT_MAX = 255    /*!< Maximum alpha and white RGB component. */
};

/** Menu RSP/RDP setup list, ending before the geometry-buffer selector.
 * @ghidraAddress USA: 0x80095f70
 */
extern const Gfx g_adMenuRenderSetupDisplayList[MENU_TRANSITION_SETUP_COMMANDS];
/** Nonzero selects geometry buffer zero; zero selects buffer one, then the flag is inverted.
 * @ghidraAddress USA: 0x80096040
 */
extern s32 g_nMenuFrameUseFirstBuffer;
/** Render-call count used to delay empty-menu fallback clearing; increments with unsigned wrap.
 * @ghidraAddress USA: 0x80096044
 */
extern u32 g_dwMenuTransitionRenderedFrames;

/** Draw menu geometry, fades, and scatter transitions, then advance close countdowns.
 * Emit the menu setup display-list reference and perspective normalisation first. Sample exit
 * state before emission. States two and three select the scatter descriptor and bypass menu/fade
 * drawing. Other nonzero states prepare scatter rendering before ordinary phase handling.
 * Clear black during drain/wait/ready phases, or an active phase with the clear request set.
 * Active-menu drawing selects a geometry buffer, inverts its selector, clears both allocation
 * counters, and publishes the frame pointer during screen callbacks. Clear the pointer afterwards.
 * Nonzero fade invokes a white overlay with alpha clamped to zero through 255 after signed
 * division by 256 towards zero; zero fade skips the overlay entirely.
 * Reread exit state before tile rendering and after its callbacks. State one advances to two
 * and clears the depth-clear request. Always advance screen-close countdowns, then increment
 * the current shared render-call count. Callback changes to shared state remain visible.
 * @param phase Menu worker phase from MENU_WORKER_INACTIVE through MENU_WORKER_FADE_IN.
 * @param fade Signed 16.16 opacity; normally zero through 65536, with out-of-range values clamped.
 * @pre Graphics storage permits the two entry commands and every invoked helper's output.
 * During active-menu drawing, both geometry buffers address complete writable MenuGraphicsFrame
 * objects. Shared state, palette/material resources, framebuffers, and transition callbacks are
 * initialised. Geometry, display-list, and global storage are disjoint and writers are serialised.
 * @ghidraAddress USA: 0x8005c0a8
 */
void RenderMenuTransitionFrame(s32 phase, s32 fade);

/** Prepare captured framebuffer rendering and select a transition descriptor.
 * Clear the current colour target, then bind the race colour buffer as the depth image
 * and the race depth buffer as the colour image. Save progress and the random state,
 * then select the requested identifier or the terminating default descriptor.
 * @param identifier Transition-table identifier; menu rendering uses the scatter effect.
 * @param progress Signed 16.16 progress forwarded unchanged to transition callbacks.
 * @pre Depth and colour framebuffer pointers, the graphics cursor, random state, and
 * the terminated descriptor table are initialised. The command list has nine free entries.
 * @ghidraAddress USA: 0x800ef69c
 */
void PrepareFramebufferTileTransition(s32 identifier, s32 progress);

/** Render eligible menu screen layers through their callbacks.
 * Skip layers pending initialisation or closure. Publish the executing index for each callback,
 * restore the outside-callback sentinel afterwards, and synchronise the graphics pipeline.
 * @param clearIfEmpty Nonzero clears white when no layer was rendered; zero preserves the buffer.
 * @pre Layer counts, descriptors, input records, callbacks, and graphics storage are valid.
 * Callbacks preserve a valid executing index and allocate within the published geometry frame.
 * @ghidraAddress USA: 0x8005ef40
 */
void RenderMenuScreenStack(s32 clearIfEmpty);

/** Emit a fullscreen rectangle with primitive colour and supplied opacity.
 * Alpha below 255 selects translucent rendering; higher alpha selects opaque rendering.
 * Colour and opacity fields use their low bytes. Subsequent commands use the resulting render
 * state after the rectangle.
 * @param alpha Signed opacity controlling the render mode and primitive alpha byte.
 * @param red Red component packed into the primitive colour word.
 * @param green Green component packed into the primitive colour word.
 * @param blue Blue component packed into the primitive colour word.
 * @pre Graphics cursor has sufficient space and the target framebuffer is initialised.
 * @ghidraAddress USA: 0x8005fa28
 */
void DrawFullScreenColorOverlay(s32 alpha, s32 red, s32 green, s32 blue);

/** Prepare a framebuffer scatter fade using the current menu projection.
 * Clamp signed 16.16 progress to an eight-bit gray overlay, then configure
 * antialiased translucent rendering and inverse-alpha primitive colour.
 * @param progress Signed 16.16 fade progress.
 * @pre The menu projection, perspective factor, and display-list cursor are valid.
 * @ghidraAddress USA: 0x800f00d8
 */
void PrepareFramebufferScatterFade(s32 progress);

#endif
