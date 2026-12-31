#include "n64/transition/framebufferfold.h"

#include "gu.h"
#include "n64/graphics/raceviewport.h"
#include "n64/runtime/graphicsmemory.h"

enum {
    FRAMEBUFFER_FOLD_HALF_PROGRESS = 32768,
    FRAMEBUFFER_FOLD_DROP_DURATION = 3072,
    FRAMEBUFFER_FOLD_PIVOT_X = 160
};

#define FRAMEBUFFER_FOLD_INITIAL_ROLL_RATE (-30.0 / 32768.0)
#define FRAMEBUFFER_FOLD_INITIAL_PITCH_RATE (-45.0 / 32768.0)
#define FRAMEBUFFER_FOLD_LATE_ROLL_RATE (1.0 / 256.0)
#define FRAMEBUFFER_FOLD_HALF_ROLL 30.0
#define FRAMEBUFFER_FOLD_HALF_PITCH -45.0f
#define FRAMEBUFFER_FOLD_DROP_RATE (1.0 / 256.0)
#define FRAMEBUFFER_FOLD_RISE_RATE (1.0 / 32.0)
#define FRAMEBUFFER_FOLD_DEPTH_RATE (1.0 / 64.0)
#define FRAMEBUFFER_FOLD_RISE_OFFSET 8.0

u32 *BuildFramebufferFoldTransform(s32 progress) {
    Mtx translation;
    Mtx rotation;
    Mtx *matrix;
    s32 lateProgress;
    f32 zero;

    matrix = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
    lateProgress = progress - FRAMEBUFFER_FOLD_HALF_PROGRESS;
    zero = 0.0f;
    guTranslate(&translation, FRAMEBUFFER_FOLD_PIVOT_X, zero, zero);
    if (progress <= FRAMEBUFFER_FOLD_HALF_PROGRESS) {
        guRotateRPY((u32 *)&rotation,
                    progress * FRAMEBUFFER_FOLD_INITIAL_ROLL_RATE,
                    progress * FRAMEBUFFER_FOLD_INITIAL_PITCH_RATE,
                    zero);
    } else {
        guRotateRPY((u32 *)&rotation,
                    -(f64)lateProgress * FRAMEBUFFER_FOLD_LATE_ROLL_RATE -
                        FRAMEBUFFER_FOLD_HALF_ROLL,
                    FRAMEBUFFER_FOLD_HALF_PITCH,
                    zero);
    }
    guMtxCatL((u32 *)&translation, (u32 *)&rotation, (u32 *)matrix);
    if (progress <= FRAMEBUFFER_FOLD_HALF_PROGRESS) {
        guTranslate(&translation, -FRAMEBUFFER_FOLD_PIVOT_X, 0.0f, 0.0f);
    } else if (lateProgress < FRAMEBUFFER_FOLD_DROP_DURATION) {
        guTranslate(&translation,
                    -FRAMEBUFFER_FOLD_PIVOT_X,
                    -(f64)lateProgress * FRAMEBUFFER_FOLD_DROP_RATE,
                    0.0f);
    } else {
        lateProgress -= FRAMEBUFFER_FOLD_DROP_DURATION;
        guTranslate(&translation,
                    -FRAMEBUFFER_FOLD_PIVOT_X,
                    lateProgress * FRAMEBUFFER_FOLD_RISE_RATE - FRAMEBUFFER_FOLD_RISE_OFFSET,
                    lateProgress * FRAMEBUFFER_FOLD_DEPTH_RATE);
    }
    guMtxCatL((u32 *)matrix, (u32 *)&translation, (u32 *)matrix);
    return (u32 *)matrix;
}
