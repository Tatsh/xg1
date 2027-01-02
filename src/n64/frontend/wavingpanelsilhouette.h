#ifndef XG1_N64_WAVINGPANELSILHOUETTE_H
#define XG1_N64_WAVINGPANELSILHOUETTE_H

/**
 * @file
 * Drawing of a translucent black silhouette over the mesh of a waving artwork panel.
 */

#include "n64/frontend/wavingartwork.h"

/**
 * Append a black translucent silhouette using the panel's existing mesh vertices.
 * Resolve the movable vertex handle once, then select the current graphics bank. Cached panel
 * vertices and textures are unused. Emit pipe synchronisation, antialiased translucent rendering
 * with depth comparison, primitive-colour combining, and primitive depth 65535 with zero delta.
 * Select black with alpha 128 for a nonzero request or 64 for zero. Four overlapping two-row
 * vertex loads draw seven quads each as two triangles. Finish with pipe synchronisation and
 * pixel depth selection. The function does not update vertices, matrices, or oscillator state.
 * @param panel Readable complete panel with a valid movable vertex allocation handle.
 * @param highOpacity Nonzero selects alpha 128; zero selects alpha 64.
 * @pre The handle resolver returns two consecutive 40-vertex banks. The post-resolver graphics
 * bank is zero or one, and the command cursor has room for 68 commands (544 bytes). Existing
 * matrix and graphics setup supports the mesh. Command output does not overlap the panel or
 * vertex allocation. Resolver changes to the bank and command cursor affect command output.
 * Arena-only panels require an independently valid movable handle before this function is used.
 * @ghidraAddress USA: 0x800fd68c
 */
void DrawWavingPanelSilhouette(WavingArtworkPanel *panel, s32 highOpacity);

#endif
