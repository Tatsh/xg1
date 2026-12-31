#include "n64/frontend/proceduralheat.h"

#include "common/random.h"

enum {
    HEAT_TEXTURE_WIDTH = 32,
    HEAT_TEXTURE_HEIGHT = 48,
    HEAT_SOURCE_COUNT = 8,
    HEAT_ANCHORED_SOURCE_CENTER = 16,
    HEAT_MAXIMUM_INTENSITY = 48,
    HEAT_SOURCE_RANDOM_RANGE = 96,
    HEAT_SOURCE_DRIFT_DIVISOR = 32
};

void UpdateProceduralHeatTextureSources(ProceduralHeatPool *pool, SceneObject *previous) {
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 drift;
    s32 value;
    s32 distance;
    s32 span;
    ProceduralHeatSource *source;
    u8 *bottom;

    if (pool->styleCount != 0) {
        for (i = 0; i < pool->styleCount; i++) {
            bottom = pool->styles[i].view.intensity + HEAT_TEXTURE_WIDTH * HEAT_TEXTURE_HEIGHT;
            pool->styles[i].view.sources[0].x = HEAT_ANCHORED_SOURCE_CENTER;
            for (j = HEAT_TEXTURE_WIDTH - 1; j >= 0; j--) {
                bottom[j] = 0;
            }
            for (j = 0; j < HEAT_SOURCE_COUNT; j++) {
                source = &pool->styles[i].view.sources[j];
                for (x = source->x - source->radius; x < source->x + source->radius; x++) {
                    if ((u32)x < HEAT_TEXTURE_WIDTH) {
                        distance = source->x - x;
                        if (distance < 0) {
                            distance = -distance;
                        }
                        value = bottom[x] + source->intensity - distance;
                        if (value < HEAT_MAXIMUM_INTENSITY) {
                            bottom[x] = value;
                        } else {
                            bottom[x] = HEAT_MAXIMUM_INTENSITY;
                        }
                    }
                }
                drift = GenerateBoundedGameRandom(HEAT_SOURCE_RANDOM_RANGE);
                drift /= HEAT_SOURCE_DRIFT_DIVISOR;
                drift--;
                source->x += drift;
                span = HEAT_TEXTURE_WIDTH - source->radius * 2;
                if (source->x < source->radius) {
                    source->x += span;
                }
                if (source->x >= HEAT_TEXTURE_WIDTH - source->radius) {
                    source->x -= span;
                }
            }
            for (y = 0; y < HEAT_TEXTURE_HEIGHT; y++) {
                for (value = 0; value < HEAT_TEXTURE_WIDTH; value++) {
                    j = pool->styles[i]
                            .view.intensity[y * HEAT_TEXTURE_WIDTH + value + HEAT_TEXTURE_WIDTH];
                    if (j > 0) {
                        j--;
                    }
                    pool->styles[i].view.intensity[y * HEAT_TEXTURE_WIDTH + value] = j;
                }
            }
        }
    }
}
