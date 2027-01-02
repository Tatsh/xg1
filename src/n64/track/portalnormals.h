#ifndef XG1_N64_PORTALNORMALS_H
#define XG1_N64_PORTALNORMALS_H

/**
 * @file
 * Per-frame update of portal membrane vertex normals.
 */

#include "n64/track/portalwaves.h"

/** Tangent X component, in membrane mesh units between neighbouring columns.
 * @ghidraAddress USA: 0x8009df20
 */
#define PORTAL_NORMAL_COLUMN_SPACING 20.0f
/** Tangent Y component, in membrane mesh units between neighbouring rows.
 * @ghidraAddress USA: 0x8009df24
 */
#define PORTAL_NORMAL_ROW_SPACING -20.0f
/** Scale from unit normals to signed-byte vertex components.
 * @ghidraAddress USA: 0x8009df18
 */
#define PORTAL_NORMAL_COMPONENT_SCALE 127.0f

/** Two track-portal vertex banks shared by all track portal endpoints.
 * Each bank has PORTAL_WAVE_SAMPLES complete sixteen-byte vertices.
 * @ghidraAddress USA: 0x80183398
 */
extern Vtx *g_apTrackPortalMembraneVertices[2];

/** Update normal bytes in both portal styles for the selected bank once per render frame.
 * Use forward height differences except on the final row and column, where backward
 * differences preserve tangent orientation. Cross and normalise both tangents, scale by
 * 127, and truncate each component to its stored byte representation. Preserve positions,
 * texture coordinates, flags, and alpha. A matching frame stamp skips every vertex write.
 * @param camera Scene render callback argument; unused by this routine.
 * @param simulation Writable simulation with 100 finite height samples and a frame stamp.
 * @param bank Vertex bank index, zero or one, shared by track and recovery portal styles.
 * @pre Both selected banks have 100 writable vertices, with storage disjoint from simulation.
 * Height differences and normalisation intermediates remain finite and nondegenerate.
 * @ghidraAddress USA: 0x800d7494
 */
void UpdatePortalMembraneVertexNormals(const RacerCameraState *camera,
                                       PortalMembraneSimulation *simulation,
                                       s32 bank);

#endif
