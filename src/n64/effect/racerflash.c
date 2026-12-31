#include "n64/race/racer.h"

void SetRacerScreenFlash(RacerState *racer, f32 intensity, f32 delayFrames, s32 colorIndex) {
    racer->screenFlashIntensity = intensity;
    racer->screenFlashDelayFrames = delayFrames;
    racer->screenFlashColor[0] = g_abRacerScreenFlashColors[colorIndex][0];
    racer->screenFlashColor[1] = g_abRacerScreenFlashColors[colorIndex][1];
    racer->screenFlashColor[2] = g_abRacerScreenFlashColors[colorIndex][2];
    racer->screenFlashColor[3] = g_abRacerScreenFlashColors[colorIndex][3];
}
