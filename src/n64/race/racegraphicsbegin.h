#ifndef XG1_N64_RACEGRAPHICSBEGIN_H
#define XG1_N64_RACEGRAPHICSBEGIN_H

/**
 * @file
 * Frame buffers, depth buffer, and display-list set-up at the start of a race graphics frame.
 */

#include "n64/runtime/raceworker_types.h"

/** Race colour/depth dimensions and original setup-list extents. */
enum {
    RACE_GRAPHICS_SCREEN_WIDTH = 320,     /*!< Full framebuffer width in pixels. */
    RACE_GRAPHICS_SCREEN_HEIGHT = 240,    /*!< Full framebuffer height in pixels. */
    RACE_GRAPHICS_RSP_SETUP_COMMANDS = 4, /*!< RSP setup commands including the end command. */
    RACE_GRAPHICS_RDP_SETUP_COMMANDS = 18 /*!< RDP setup commands including the end command. */
};

/** Virtual base converted to a physical RSP segment-one base; initially null.
 * @ghidraAddress USA: 0x80095680
 */
extern void *g_pRaceGraphicsSegmentBase;
/** First command of the active race graphics frame.
 * @ghidraAddress USA: 0x80175f44
 */
extern Gfx *g_pRaceFrameCommandStart;
/** Base of the active frame's shared display-list and vertex scratch arena.
 * @ghidraAddress USA: 0x801676b0
 */
extern u8 *g_pRaceFrameScratchBase;
/** Nonzero requests depth clearing at each frame start; the renderer does not reset the request.
 * @ghidraAddress USA: 0x80095674
 */
extern s32 g_nClearDepthBufferAtFrameStart;
/** Full-screen 16-bit depth storage ending at the four-megabyte RDRAM boundary.
 * @ghidraAddress USA: 0x803da400
 */
extern u16 g_awRaceDepthBuffer[RACE_GRAPHICS_SCREEN_WIDTH * RACE_GRAPHICS_SCREEN_HEIGHT];
/** Current race depth-buffer pointer, reset to g_awRaceDepthBuffer at frame start.
 * @ghidraAddress USA: 0x80175fd4
 */
extern u16 *g_pRaceDepthBuffer;
/** Colour buffer sampled before setup; the final image command rereads the frame pointer.
 * @ghidraAddress USA: 0x80162ef0
 */
extern u16 *g_pRaceColorBuffer;
/** Viewport, geometry, and texture-disable setup followed by a list terminator.
 * @ghidraAddress USA: 0x800973d0
 */
extern const Gfx g_adRaceGraphicsRspSetup[RACE_GRAPHICS_RSP_SETUP_COMMANDS];
/** Full-screen scissor and RDP defaults followed by pipe sync and a list terminator.
 * @ghidraAddress USA: 0x80097148
 */
extern const Gfx g_adRaceGraphicsRdpSetup[RACE_GRAPHICS_RDP_SETUP_COMMANDS];

/**
 * Bind a race frame, toggle the matrix bank, and append graphics setup.
 * Publish command and scratch bases, reset matrix/reflection counts, and publish colour/depth
 * pointers. Set segment zero to zero and segment one to its translated global base. Append
 * original RSP/RDP lists and the translated depth image. A nonzero clear request selects fill
 * mode, targets the depth buffer as colour storage, and fills the full screen with maximum
 * packed depth and zero delta. Finish with pipe sync and the translated frame colour image.
 * Append seven commands without clearing or twelve with clearing. The fill-cycle mode persists
 * after a clear; following rendering must select its required cycle mode.
 * @param frame Writable complete frame allocation with command, scratch, and framebuffer storage.
 * The framebuffer pointer is reread for the final colour image after translation helpers run.
 * @param unused Unused scheduler argument; callers pass zero.
 * @pre Frame and graphics globals do not overlap. Command capacity includes twelve commands.
 * Address translation services are initialised. The framebuffer provides 320 by 240 halfwords.
 * Existing unrecovered frame header/link/tail ranges remain unfinished and are preserved.
 * @ghidraAddress USA: 0x8006da40
 */
void BeginRaceGraphicsFrame(RaceWorkerGraphicsFrameCandidate *frame, s32 unused);

#endif
