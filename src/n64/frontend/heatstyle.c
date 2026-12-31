#include "common/memory.h"
#include "common/random.h"
#include "n64/frontend/proceduralheat.h"

enum {
    HEAT_STYLE_WIDTH = 32,
    HEAT_STYLE_HEIGHT = 48,
    HEAT_STYLE_SOURCE_COUNT = 8,
    HEAT_STYLE_INITIAL_SOURCE_RADIUS = 6,
    HEAT_STYLE_INITIAL_SOURCE_INTENSITY = 6,
    HEAT_STYLE_ANCHORED_SOURCE_RADIUS = 15,
    HEAT_STYLE_ANCHORED_SOURCE_INTENSITY = 15,
    HEAT_STYLE_OPAQUE_BLACK = 1,
    HEAT_STYLE_RESET_RANDOM_RANGE = 64,
    HEAT_STYLE_RESET_RANDOM_BIAS = 256
};

ProceduralHeatStyleView *AcquireProceduralTextureStyle(s32 selector) {
    ProceduralHeatPool *pool;
    ProceduralHeatStyle *style;
    s32 i;
    s32 index;

    pool = g_pProceduralHeatPool;
    if (pool->styleCount < PROCEDURAL_HEAT_STYLE_CAPACITY) {
        style = &pool->styles[pool->styleCount];
        style->view.colorTexture = AllocateMainResourceArena(HEAT_STYLE_WIDTH * HEAT_STYLE_HEIGHT *
                                                             sizeof(*style->view.colorTexture));
        style->view.intensity =
            AllocateMainResourceArena(HEAT_STYLE_WIDTH * (HEAT_STYLE_HEIGHT + 1));
        style->view.detailTexture =
            AllocateMainResourceArena(HEAT_STYLE_WIDTH * HEAT_STYLE_HEIGHT / 2);
        style->view.palette = g_apProceduralHeatPalettes[selector];
        style->unrecoveredResetState[0] = 0;
        style->unrecoveredResetState[1] =
            GenerateBoundedGameRandom(HEAT_STYLE_RESET_RANDOM_RANGE) + HEAT_STYLE_RESET_RANDOM_BIAS;
        style->style = selector;
        for (i = 0; i < HEAT_STYLE_WIDTH * HEAT_STYLE_HEIGHT; i++) {
            style->view.colorTexture[i] = HEAT_STYLE_OPAQUE_BLACK;
            style->view.intensity[i] = 0;
            style->view.detailTexture[i / 2] = 0;
        }
        for (; i < HEAT_STYLE_WIDTH * (HEAT_STYLE_HEIGHT + 1); i++) {
            style->view.intensity[i] = 0;
        }
        for (i = 0; i < HEAT_STYLE_SOURCE_COUNT; i++) {
            style->view.sources[i].x = GenerateBoundedGameRandom(HEAT_STYLE_WIDTH);
            style->view.sources[i].radius = HEAT_STYLE_INITIAL_SOURCE_RADIUS;
            style->view.sources[i].intensity = HEAT_STYLE_INITIAL_SOURCE_INTENSITY;
        }
        style->view.sources[0].radius = HEAT_STYLE_ANCHORED_SOURCE_RADIUS;
        style->view.sources[0].intensity = HEAT_STYLE_ANCHORED_SOURCE_INTENSITY;
        pool->styleCount++;
    } else {
        index = GenerateBoundedGameRandom(PROCEDURAL_HEAT_STYLE_CAPACITY);
        for (i = 0; i < PROCEDURAL_HEAT_STYLE_CAPACITY; i++) {
            if (pool->styles[index].style == selector) {
                break;
            }
            if (++index >= PROCEDURAL_HEAT_STYLE_CAPACITY) {
                index = 0;
            }
        }
        style = &pool->styles[index];
    }
    return &style->view;
}
