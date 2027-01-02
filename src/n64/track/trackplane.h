#ifndef XG1_N64_TRACKPLANE_H
#define XG1_N64_TRACKPLANE_H

/**
 * @file
 * Track plane records and the side test of a point.
 */

#include "ultratypes.h"

/** Twenty-four-byte geometric prefix of a track plane record.
 * This view is valid for plane testing; complete records have other payloads
 * and must be typed before allocation or copying.
 */
typedef struct {
    s32 origin[3]; /*!< Signed world-space plane origin. */
    f32 normal[3]; /*!< Floating-point plane normal. */
} TrackPlane;

/** Test whether a point lies on or above a track plane.
 * Zero, positive, and unordered dot products return one; null returns zero.
 * @param plane Readable geometric plane prefix, or null.
 * @param x Point X in world coordinates.
 * @param y Point Y in world coordinates.
 * @param z Point Z in world coordinates.
 * @return One unless the plane is null or its signed dot product is negative.
 * @pre Nonnull plane storage contains all six fields and DotProduct3 can read the local vectors.
 * @ghidraAddress USA: 0x800a1cb4
 */
s32 IsPointOnNonnegativeSideOfTrackPlane(const TrackPlane *plane, f32 x, f32 y, f32 z);

#endif
