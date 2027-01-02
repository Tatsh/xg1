#ifndef XG1_COMMON_FLOATAPPROACH_H
#define XG1_COMMON_FLOATAPPROACH_H

/**
 * @file
 * Stepwise approach of a float value toward a target.
 */

#include "ultratypes.h"

/**
 * Move a float toward a target by one step using the truncated integer difference.
 * Differences with magnitude below one leave the current value unchanged. A step
 * larger than the truncated magnitude snaps to the target.
 * @param current Current value.
 * @param target Desired value.
 * @param step Positive change allowed this call.
 * @return The unchanged, stepped, or target value.
 * @pre The difference is finite and representable as a signed 32-bit integer other
 * than its minimum value; step is positive.
 * @ghidraAddress USA: 0x800b3194
 */
f32 ApproachFloatUsingTruncatedDifference(f32 current, f32 target, f32 step);

#endif
