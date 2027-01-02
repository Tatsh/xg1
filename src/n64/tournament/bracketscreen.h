#ifndef XG1_N64_BRACKETSCREEN_H
#define XG1_N64_BRACKETSCREEN_H

/**
 * @file
 * Input handling and rendering of the tournament bracket screen.
 */

#include "n64/frontend/menu.h"

/** Resident heading format enabling shadows, region, alignment, height, colour, and wide text.
 * The seven bytes comprise "/rmzcs" and a terminator in the shared read-only data region.
 * @ghidraAddress USA: 0x8009ea0c
 */
extern const char g_szTournamentBracketHeadingFormat[7];

/** Process accept or return input, then advance the bracket background.
 * @param input Controller input array indexed by the active frontend port.
 * @param active Nonzero while this screen accepts controller input.
 * @ghidraAddress USA: 0x800f36a8
 */
void UpdateTournamentBracketScreenInput(MenuControllerInput *input, s32 active);

/** Render the tournament bracket, heading, and horizontal frame separators.
 * Draw the opaque black animated background and rotating bracket background model first.
 * Place the bracket root at Y 120 and X 132 for fewer than three entrants, 172 for three
 * or four, 212 for five through eight, or 228 for nine or more. Pass the current entrant
 * count and count minus two as the root match to the subtree renderer.
 * Begin font rendering, resolve localised heading 0x5c, and draw a centred, shadowed white
 * heading in a 320-by-1 region at (0,32), using font height sixteen. End font rendering,
 * select translucent untextured shading, and queue two full-width two-pixel separators
 * at Y 40 and 220 with opposite white-to-dim corner gradients. Flush the quad batch last.
 * Helper updates to the shared graphics cursor take effect before subsequent rendering.
 * @param input Unused frontend controller input array; not dereferenced.
 * @param active Unused sampled focus flag, normally zero or one.
 * @pre Tournament and menu resources, font state, and quad storage are initialised. Entrant
 * count is two through sixteen with a valid tournament tree. The current graphics frame
 * has sufficient matrices, vertices, and command space for all rendering helpers.
 * @ghidraAddress USA: 0x800f40c4
 */
void RenderTournamentBracketScreen(MenuControllerInput *input, s32 active);

#endif
