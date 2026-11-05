#ifndef XG1_CAMERA_H
#define XG1_CAMERA_H

#include "ultratypes.h"

/* shortcut: only view vectors are recovered, extend before allocation or array access. */
typedef struct RacerCameraState {
    f32 eyePosition[3];
    f32 targetPosition[3];
    f32 upVector[3];
} RacerCameraState;

#endif
