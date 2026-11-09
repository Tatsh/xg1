#ifndef XG1_COMMON_MENUTRIANGLE_H
#define XG1_COMMON_MENUTRIANGLE_H

#include "common/libultra/include/ultratypes.h"

/** Two-axis oscillator with two phase and modulation components per axis. */
typedef struct {
    f32 position[2];           /*!< Current horizontal and vertical displacement. */
    f32 phase[2][2];           /*!< Wave phases for each axis and component. */
    f32 modulationPhase[2][2]; /*!< Phases modulating the wave increments. */
    f32 modulationRate[2][2];  /*!< Per-component modulation phase increments. */
    f32 speed;                 /*!< Speed multiplier supplied at initialisation. */
} ProceduralPointOscillator;

/** Oscillating triangle centre, three vertex offsets, and cyclic colour phase. */
typedef struct {
    ProceduralPointOscillator center;      /*!< Centre oscillator, initialised at speed one. */
    ProceduralPointOscillator vertices[3]; /*!< Vertex oscillators, initialised at speed 0.5. */
    s32 colorPhase;                        /*!< Tick phase normally wrapped at 512. */
} AnimatedTriangleState;

/** Number of ticks before a triangle colour phase repeats. */
#define ANIMATED_TRIANGLE_COLOR_PERIOD 512U

#endif
