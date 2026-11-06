#ifndef XG1_RACEVIEWPORT_H
#define XG1_RACEVIEWPORT_H

#include "ultratypes.h"

enum {
    RACE_VIEWPORT_SINGLE,
    RACE_VIEWPORT_TWO_HORIZONTAL,
    RACE_VIEWPORT_TWO_VERTICAL,
    RACE_VIEWPORT_FOUR,
    RACE_VIEWPORT_THREE_QUADRANTS,
    RACE_VIEWPORT_THREE_TOP_WIDE,
    RACE_VIEWPORT_THREE_LEFT_TALL
};

/** @ghidraAddress USA: 0x8009567c */
extern s32 g_nSplitScreenLayout;

/** @ghidraAddress USA: 0x8006b1ac */
void RenderRaceSceneViewport(
    s32 cameraIndex, f32 farClipScale, s32 viewportIndex, f32 fieldOfView, s32 modelDetailMode);

#endif
