#ifndef XG1_N64_SCHEDULEDANIMATIONRENDER_H
#define XG1_N64_SCHEDULEDANIMATIONRENDER_H

/**
 * @file
 * Rendering of enabled scheduled scene animations and visibility tracking of idle sequences.
 */

#include "n64/graphics/raceviewportcamera.h"

/** Extra world units added to the camera far distance for enabled animation rendering.
 * Inactive-sequence visibility uses the descriptor's distance scale without this margin.
 * @ghidraAddress USA: 0x8009ee20
 */
#define SCHEDULED_ANIMATION_RENDER_DISTANCE_MARGIN 500.0f

/** Render enabled scheduled animations and refresh visibility of eligible idle sequences.
 * Always publish the camera as the animation view context, including for nonpositive counts.
 * For each loaded entry, add the descriptor origin to camera eye coordinates in float precision.
 * Enabled entries bypass lap and activation-distance tests. Publish the translated eye, set
 * the model distance to float(camera far distance) plus 500, enable world coordinates, and
 * update/render the state. Clear world-coordinate mode after the helper without restoring its
 * previous value, then record the fresh simulation tick as the entry's last-visible tick.
 * Idle entries use the signed high half of the racer's packed progress as the lap, clamped
 * to at least one. N64 builds retain the original unmasked shift and SRAV modulo-32 counts;
 * ISO C does not define oversized shifts. When the lap bit is enabled, subtract
 * first-slot animation position from the translated eye, exchanging Y/Z and negating animation
 * Z before the Y subtraction. Each double difference narrows to float before squaring.
 * Record visibility only when float squared distance is strictly less than the squared float
 * product of camera far distance and descriptor distance scale. Equal distances are invisible.
 * Playback flags are never enabled here; the separate schedule updater observes visibility.
 * Helper changes to camera fields, tables, count, and tick affect subsequent reads. The initial
 * view context is not restored after helpers. Descriptor tail bytes remain unrecovered.
 * @param camera Readable complete race camera, or null when the loaded count is nonpositive.
 * @pre Positive counts fit the eight-entry tables, and descriptors and state allocations are
 * complete and accessible. Idle entries require a readable racer. Relevant coordinates and
 * arithmetic are finite, including float squares. Helpers preserve valid referenced storage
 * and bounded counts. Enabled animation states satisfy update/render helper requirements.
 * @ghidraAddress USA: 0x800fbbd0
 */
void RenderAndActivateScheduledSceneAnimations(RaceViewportCameraCandidate *camera);

#endif
