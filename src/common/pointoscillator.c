#include "common/libultra/include/math.h"
#include "common/menutriangle.h"

#define POINT_OSCILLATOR_TWO_PI 6.283185307179586
#define POINT_OSCILLATOR_MODULATION_SCALE 0.015625
#define POINT_OSCILLATOR_MODULATION_BIAS 1.5
#define POINT_OSCILLATOR_WAVE_AVERAGE 0.5f

void AdvanceProceduralPointOscillator(ProceduralPointOscillator *point) {
    s32 axis;
    s32 component;
    f32 modulationPhase;

    for (axis = 0; axis < PROCEDURAL_POINT_AXIS_COUNT; axis++) {
        point->position[axis] = (sinf(point->phase[axis][PROCEDURAL_POINT_WAVE_FIRST]) +
                                 sinf(point->phase[axis][PROCEDURAL_POINT_WAVE_SECOND])) *
                                POINT_OSCILLATOR_WAVE_AVERAGE;
        for (component = 0; component < PROCEDURAL_POINT_WAVE_COUNT; component++) {
            modulationPhase = point->modulationPhase[axis][component];
            point->phase[axis][component] =
                (f32)((f64)point->phase[axis][component] +
                      ((f64)sinf(modulationPhase) + POINT_OSCILLATOR_MODULATION_BIAS) *
                          ((f64)point->speed * POINT_OSCILLATOR_MODULATION_SCALE));
            point->modulationPhase[axis][component] +=
                point->modulationRate[axis][component] * point->speed;
            if ((f64)point->phase[axis][component] >= POINT_OSCILLATOR_TWO_PI) {
                point->phase[axis][component] =
                    (f32)((f64)point->phase[axis][component] - POINT_OSCILLATOR_TWO_PI);
            }
            if ((f64)point->modulationPhase[axis][component] >= POINT_OSCILLATOR_TWO_PI) {
                point->modulationPhase[axis][component] =
                    (f32)((f64)point->modulationPhase[axis][component] - POINT_OSCILLATOR_TWO_PI);
            }
        }
    }
}
