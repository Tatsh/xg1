#ifndef XG1_N64_PORTALMEMBRANE_H
#define XG1_N64_PORTALMEMBRANE_H

/**
 * @file
 * Rendering of portal membranes, with their lights and display lists.
 */

#include "n64/race/camera.h"
#include "n64/track/portal.h"

/**
 * Draw a reflected, lit, scrolling portal membrane using its current path sample and opening.
 * Track endpoints and racer endpoints share transit state but differ in their enclosing records.
 * Endpoint kind selects a fixed light set; values outside the six roles preserve previous lights.
 * The selected reflection record and current scene matrix slot are overwritten. One scene matrix
 * slot is consumed. Display-list and matrix storage must have sufficient capacity.
 * @param camera Readable camera eye and up vectors in world coordinates.
 * @param state Readable transit state with writable reflection records and a valid active sample.
 * @param bufferIndex Reflection, vertex, and matrix bank index, zero or one.
 * @pre Camera up and the generated reflection direction define a nondegenerate view.
 * @ghidraAddress USA: 0x800d6918
 */
void RenderPortalMembrane(const RacerCameraState *camera,
                          PortalTransitState *state,
                          s32 bufferIndex);

/** Cyan ambient and directional colours for track portals. @ghidraAddress USA: 0x8010b618 */
extern const Lights2 g_sPortalTrackLights;
/** Yellow ambient and directional colours for teleport exits. @ghidraAddress USA: 0x8010b640 */
extern const Lights2 g_sPortalTeleportExitLights;
/** Magenta ambient and directional colours for teleport entries. @ghidraAddress USA: 0x8010b668 */
extern const Lights2 g_sPortalTeleportEntryLights;
/** Red ambient and directional colours for recovery portals. @ghidraAddress USA: 0x8010b690 */
extern const Lights2 g_sPortalRecoveryLights;
/** Shared geometry and RDP setup before membrane transforms. @ghidraAddress USA: 0x8010b3a0 */
extern const Gfx g_adPortalMembraneSetup[];
/** Texture and tile setup before the scrolling origin update. @ghidraAddress USA: 0x8010b3f8 */
extern const Gfx g_adPortalMembraneTextureSetup[];
/** Triangles joining three rows loaded in the vertex cache. @ghidraAddress USA: 0x8010b470 */
extern const Gfx g_adPortalMembraneTripleRowTriangles[];
/** Join a cached row to two newly loaded rows. @ghidraAddress USA: 0x8010b508 */
extern const Gfx g_adPortalMembraneContinuingRowsTriangles[];
/** Join the penultimate and final rows in the vertex cache. @ghidraAddress USA: 0x8010b5a0 */
extern const Gfx g_adPortalMembraneFinalRowTriangles[];
/** Membrane texture scale, blend mode, and colour combiner. @ghidraAddress USA: 0x8010b5f0 */
extern const Gfx g_adPortalMembraneSurfaceSetup[];

#endif
