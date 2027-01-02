#ifndef XG1_N64_LENSFLAREPROJECT_H
#define XG1_N64_LENSFLAREPROJECT_H

/**
 * @file
 * Projection of lens flare sources into the view of a race camera.
 */

#include "n64/graphics/raceviewportcamera.h"
#include "n64/scene/lensflarerender.h"

/** Update one flare's projected coordinates for the camera owner's view slot.
 * Select slot zero when the camera has no owner; otherwise use its racer's soundRacerIndex.
 * Capture the slot before any geometry calls. Multiply the far clip distance converted to float
 * by double 1.5 for ghost-only sources or double eight for halo kinds, then narrow to float.
 * Reject squared distances at or beyond the squared range and sources behind the eye-to-target
 * direction. Project the source-minus-eye displacement through the selected matrix bank.
 * Reject projected X or Y outside inclusive double limits minus 1.1 through 1.1 and depth
 * below double minus one half. Rejection clears only the slot's projectedVisible byte.
 * Acceptance sets that byte, copies projected XYZ, and stores one minus distance/range with
 * single-precision square root and division followed by double subtraction and float narrowing.
 * For a nonzero source kind, transform (0,1,0) in place with ordered component writes, then
 * negate Y. Later components use already-written earlier components; translation is included.
 * Other view fields and nonselected slots retain their previous bytes.
 * @param camera Readable complete camera, including far clip distance, owner and matrix banks.
 * @param source Writable complete flare source with four view records and a world-space origin.
 * @param matrixBank Valid camera matrix bank index, zero or one.
 * @pre Camera owner is null or its soundRacerIndex selects a flare slot zero through three.
 * Geometry and arithmetic are finite; the guarded projection helper's integer W conversion is
 * representable. Storage remains valid during calls. No storage or index error is reported.
 * Existing scene-header and camera ranges remain explicitly unrecovered in their draft types.
 * @ghidraAddress USA: 0x800ff1c4
 */
void ProjectLensFlareSourceForView(RaceViewportCameraCandidate *camera,
                                   LensFlareSource *source,
                                   s32 matrixBank);

#endif
