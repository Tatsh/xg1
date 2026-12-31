#include "common/random.h"
#include "n64/frontend/modecategoryitem.h"

enum {
    MODE_DECORATION_RANDOM_RANGE = 200,
    MODE_DECORATION_SPAWN_THRESHOLD = 3,
    MODE_DECORATION_MAX_ACTIVE = 2,
    MODE_DECORATION_RANDOM_CENTER = 100,
    MODE_DECORATION_FADE_PEAK = 128,
    MODE_DECORATION_LIFETIME = 255,
    MODE_DECORATION_INACTIVE = -1
};

#define MODE_DECORATION_VELOCITY_STEP 0.005
#define MODE_DECORATION_VELOCITY_GRID 8.0f
#define MODE_DECORATION_VELOCITY_GRID_INVERSE 0.125
#define MODE_DECORATION_START_DISTANCE 128.0f
/* GCC 2.7.2 folds this reciprocal to the original stored double. */
#define MODE_DECORATION_SCALE_STEP (1.0 / 266.0)
#define MODE_DECORATION_MIN_SCALE 0.75

void UpdateModeCategoryDecorativeSprites(MenuEntry *panel, s32 category) {
    ModeCategoryDecoration *decoration;
    s32 active = 0;
    s32 count = 0;

    (void)panel;
    decoration = g_apModeCategoryDecorations[category];
    while (decoration->spriteIndex >= 0) {
        if (decoration->age >= 0) {
            decoration->age = (s32)((u32)decoration->age + 1);
            decoration->x += decoration->velocityX;
            decoration->y += decoration->velocityY;
            if (decoration->age < MODE_DECORATION_FADE_PEAK) {
                decoration->opacity = (s32)((u32)decoration->age * 2);
            } else {
                decoration->opacity =
                    (s32)(((u32)MODE_DECORATION_LIFETIME - (u32)decoration->age) * 2);
            }
            if (decoration->age >= MODE_DECORATION_LIFETIME) {
                decoration->age = MODE_DECORATION_INACTIVE;
            }
            active++;
        }
        decoration++;
        count++;
    }
    if (active > 0) {
        if (active >= MODE_DECORATION_MAX_ACTIVE) {
            return;
        }
        if (GenerateBoundedGameRandom(MODE_DECORATION_RANDOM_RANGE) >=
            MODE_DECORATION_SPAWN_THRESHOLD) {
            return;
        }
    }
    decoration = &g_apModeCategoryDecorations[category][GenerateBoundedGameRandom((s16)count)];
    if (decoration->age >= 0) {
        return;
    }
    decoration->age = 0;
    decoration->opacity = 0;
    decoration->velocityX = (f32)(GenerateBoundedGameRandom(MODE_DECORATION_RANDOM_RANGE) -
                                  MODE_DECORATION_RANDOM_CENTER) *
                            MODE_DECORATION_VELOCITY_STEP;
    decoration->velocityY = (f32)(GenerateBoundedGameRandom(MODE_DECORATION_RANDOM_RANGE) -
                                  MODE_DECORATION_RANDOM_CENTER) *
                            MODE_DECORATION_VELOCITY_STEP;
    decoration->velocityX = (f32)(s32)(decoration->velocityX * MODE_DECORATION_VELOCITY_GRID) *
                            MODE_DECORATION_VELOCITY_GRID_INVERSE;
    decoration->velocityY = (f32)(s32)(decoration->velocityY * MODE_DECORATION_VELOCITY_GRID) *
                            MODE_DECORATION_VELOCITY_GRID_INVERSE;
    decoration->x = -decoration->velocityX * MODE_DECORATION_START_DISTANCE;
    decoration->y = -decoration->velocityY * MODE_DECORATION_START_DISTANCE;
    decoration->scale =
        (f32)GenerateBoundedGameRandom(MODE_DECORATION_RANDOM_RANGE) * MODE_DECORATION_SCALE_STEP +
        MODE_DECORATION_MIN_SCALE;
}
