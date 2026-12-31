#include "common/random.h"
#include "n64/frontend/menubackground.h"
#include "n64/resource/resource.h"

enum {
    PROCEDURAL_MENU_PHASE_RANDOM_MASK = 0xff,
    PROCEDURAL_MENU_PHASE_FAST_STEP = 96,
    PROCEDURAL_MENU_PHASE_MEDIUM_STEP = 70,
    PROCEDURAL_MENU_PHASE_SLOW_STEP = 40
};

void AdvanceProceduralMenuPatterns(void) {
    ProceduralMenuBackground *background =
        GetResourceHandlePointer(g_wProceduralMenuBackgroundHandle);
    s32 firstVertex;
    s32 secondVertex;
    s32 thirdVertex;
    AnimatedTriangleState *first;
    AnimatedTriangleState *second;
    AnimatedTriangleState *third;

    background->columnPhase[0] += PROCEDURAL_MENU_PHASE_FAST_STEP +
                                  (NextMixed64RandomValue() & PROCEDURAL_MENU_PHASE_RANDOM_MASK);
    background->rowPhase[0] += PROCEDURAL_MENU_PHASE_FAST_STEP +
                               (NextMixed64RandomValue() & PROCEDURAL_MENU_PHASE_RANDOM_MASK);
    background->columnPhase[1] += PROCEDURAL_MENU_PHASE_MEDIUM_STEP +
                                  (NextMixed64RandomValue() & PROCEDURAL_MENU_PHASE_RANDOM_MASK);
    background->rowPhase[1] += PROCEDURAL_MENU_PHASE_MEDIUM_STEP +
                               (NextMixed64RandomValue() & PROCEDURAL_MENU_PHASE_RANDOM_MASK);
    background->columnPhase[2] += PROCEDURAL_MENU_PHASE_SLOW_STEP +
                                  (NextMixed64RandomValue() & PROCEDURAL_MENU_PHASE_RANDOM_MASK);
    background->rowPhase[2] += PROCEDURAL_MENU_PHASE_SLOW_STEP +
                               (NextMixed64RandomValue() & PROCEDURAL_MENU_PHASE_RANDOM_MASK);

    first = &background->triangles[0];
    AdvanceProceduralPointOscillator(&first->center);
    for (firstVertex = 0; firstVertex < PROCEDURAL_MENU_TRIANGLE_COUNT; firstVertex++) {
        AdvanceProceduralPointOscillator(&first->vertices[firstVertex]);
    }
    first->colorPhase++;
    if (first->colorPhase >= (s32)ANIMATED_TRIANGLE_COLOR_PERIOD) {
        first->colorPhase -= ANIMATED_TRIANGLE_COLOR_PERIOD;
    }

    second = &background->triangles[1];
    AdvanceProceduralPointOscillator(&second->center);
    for (secondVertex = 0; secondVertex < PROCEDURAL_MENU_TRIANGLE_COUNT; secondVertex++) {
        AdvanceProceduralPointOscillator(&second->vertices[secondVertex]);
    }
    second->colorPhase++;
    if (second->colorPhase >= (s32)ANIMATED_TRIANGLE_COLOR_PERIOD) {
        second->colorPhase -= ANIMATED_TRIANGLE_COLOR_PERIOD;
    }

    third = &background->triangles[2];
    AdvanceProceduralPointOscillator(&third->center);
    for (thirdVertex = 0; thirdVertex < PROCEDURAL_MENU_TRIANGLE_COUNT; thirdVertex++) {
        AdvanceProceduralPointOscillator(&third->vertices[thirdVertex]);
    }
    third->colorPhase++;
    if (third->colorPhase >= (s32)ANIMATED_TRIANGLE_COLOR_PERIOD) {
        third->colorPhase -= ANIMATED_TRIANGLE_COLOR_PERIOD;
    }
}
