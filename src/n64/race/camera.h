#ifndef XG1_CAMERA_H
#define XG1_CAMERA_H

/**
 * @file
 * View vectors of a racer camera, passed to the render callbacks of scene objects and effects.
 */

#include "ultratypes.h"

/**
 * Incomplete prefix of a racer camera with only the view vectors recovered. Extend it before
 * using it for allocation or array access.
 */
typedef struct RacerCameraState {
    f32 eyePosition[3];    /*!< Eye position in world coordinates. */
    f32 targetPosition[3]; /*!< Point the eye looks at, in world coordinates. */
    f32 upVector[3];       /*!< Up direction of the view. */
} RacerCameraState;

#endif
