#include "common/floatapproach.h"

f32 ApproachFloatUsingTruncatedDifference(f32 current, f32 target, f32 step) {
    s32 difference;

    difference = (s32)(current - target);
    if (difference == 0) {
        return current;
    }
    if (difference < 0) {
        if ((f32)-difference < step) {
            return target;
        }
        return current + step;
    }
    if ((f32)difference < step) {
        return target;
    }
    return current - step;
}
