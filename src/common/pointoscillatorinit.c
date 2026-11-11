#include "common/menutriangle.h"
#include "common/random.h"

#define POINT_OSCILLATOR_RANDOM_BYTE_MASK 0xffU
#define POINT_OSCILLATOR_PHASE_PER_BYTE 0.02454369260617026
#define POINT_OSCILLATOR_RATE_PER_BYTE 0.0001220703125
#define POINT_OSCILLATOR_RATE_BIAS 0.01

void InitializeProceduralPointOscillator(ProceduralPointOscillator *point, f32 speed) {
    s32 axis;
    s32 component;

    for (axis = 0; axis < PROCEDURAL_POINT_AXIS_COUNT; axis++) {
        point->position[axis] = 0.0f;
        for (component = 0; component < PROCEDURAL_POINT_WAVE_COUNT; component++) {
            point->phase[axis][component] =
                (f32)((f64)(f32)(NextMixed64RandomValue() & POINT_OSCILLATOR_RANDOM_BYTE_MASK) *
                      POINT_OSCILLATOR_PHASE_PER_BYTE);
            point->modulationPhase[axis][component] =
                (f32)((f64)(f32)(NextMixed64RandomValue() & POINT_OSCILLATOR_RANDOM_BYTE_MASK) *
                      POINT_OSCILLATOR_PHASE_PER_BYTE);
            point->modulationRate[axis][component] =
                (f32)((f64)(f32)(NextMixed64RandomValue() & POINT_OSCILLATOR_RANDOM_BYTE_MASK) *
                          POINT_OSCILLATOR_RATE_PER_BYTE +
                      POINT_OSCILLATOR_RATE_BIAS);
        }
    }
    point->speed = speed;
}
