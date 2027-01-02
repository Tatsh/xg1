#ifndef XG1_N64_SAVEDPATHFRAME_H
#define XG1_N64_SAVEDPATHFRAME_H

/**
 * @file
 * Refresh of a track-path probe sample from its stored segment fraction.
 */

#include "n64/track/pathframe.h"

/** Convert signed node up-vector components from fixed twelve to floats.
 * @ghidraAddress USA: 0x8009bb74
 */
#define SAVED_PATH_FRAME_UP_SCALE (1.0f / 4096.0f)
/** Convert interpolated byte side widths to world units.
 * @ghidraAddress USA: 0x8009bb78
 */
#define SAVED_PATH_FRAME_WIDTH_SCALE 16.0f

/**
 * Refresh one path sample using its previously stored segment fraction.
 * Build each endpoint's lateral vector from scaled up crossed with the next segment displacement.
 * Build and normalise each forward vector from lateral crossed with scaled up. Cross products use
 * the original X-axis fallback. Load the saved fraction after endpoint helpers, then interpolate
 * position, unnormalised lateral vectors, and forward vectors. Normalise the resulting forward
 * vector only. Tighten each shared side width when the new interpolated width is smaller.
 * Preserve the saved fraction, up-vector samples, offsets, progress, and branch metadata.
 * @param probe Writable complete 164-byte probe with initialised fractions and width minima.
 * @param first Readable first node; its up vector establishes the first endpoint frame.
 * @param second Readable second node; its up vector establishes the second endpoint frame.
 * @param third Readable third node providing the second segment displacement.
 * @param sample Sample index, zero or one.
 * @pre Nodes do not overlap writable probe storage. Position differences fit signed 32 bits.
 * Fractions and intermediate arithmetic are finite. Every vector passed to unchecked normalisation
 * has nonzero length. Fractions are not clamped, and may extrapolate outside zero through one.
 * @ghidraAddress USA: 0x800a5e60
 */
void RefreshTrackProbeFrameAtSavedFraction(TrackPathProbeCandidate *probe,
                                           TrackPathNodeCandidate *first,
                                           TrackPathNodeCandidate *second,
                                           TrackPathNodeCandidate *third,
                                           s32 sample);

#endif
