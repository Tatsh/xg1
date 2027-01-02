#ifndef XG1_COMMON_MENUTRIANGLE_H
#define XG1_COMMON_MENUTRIANGLE_H

/**
 * @file
 * Procedural point oscillators and the animated menu triangle built from them.
 */

#include "common/libultra/include/ultratypes.h"

/** Oscillator dimensions and wave positions. */
enum {
    PROCEDURAL_POINT_AXIS_COUNT = 2, /*!< Horizontal and vertical axes. */
    PROCEDURAL_POINT_WAVE_COUNT = 2, /*!< Two phase components per axis. */
    PROCEDURAL_POINT_WAVE_FIRST = 0, /*!< First phase component. */
    PROCEDURAL_POINT_WAVE_SECOND = 1 /*!< Second phase component. */
};

/** Two-axis oscillator with two phase and modulation components per axis. */
typedef struct {
    f32 position[PROCEDURAL_POINT_AXIS_COUNT]; /*!< Current horizontal and vertical displacement. */
    f32 phase[PROCEDURAL_POINT_AXIS_COUNT]
             [PROCEDURAL_POINT_WAVE_COUNT]; /*!< Wave phases for each axis and component. */
    f32 modulationPhase[PROCEDURAL_POINT_AXIS_COUNT]
                       [PROCEDURAL_POINT_WAVE_COUNT]; /*!< Phases modulating wave increments. */
    f32 modulationRate[PROCEDURAL_POINT_AXIS_COUNT]
                      [PROCEDURAL_POINT_WAVE_COUNT]; /*!< Modulation phase increments. */
    f32 speed; /*!< Speed multiplier supplied at initialisation. */
} ProceduralPointOscillator;

/** Advance both wave axes and their modulation phases by one tick.
 * @param point Writable initialised oscillator.
 * @ghidraAddress USA: 0x800f0874
 */
void AdvanceProceduralPointOscillator(ProceduralPointOscillator *point);

/** Randomise an oscillator's phases and rates from twelve successive random bytes.
 * Set each axis position to zero. For each wave, map two random bytes to its phase
 * and modulation phase in [0, 2π), then map a third to a positive modulation rate.
 * Store the supplied speed after all random values have been consumed.
 * @param point Writable complete oscillator storage.
 * @param speed Speed multiplier for subsequent oscillator updates.
 * @pre The shared random generator is initialised.
 * @ghidraAddress USA: 0x800f0700
 */
void InitializeProceduralPointOscillator(ProceduralPointOscillator *point, f32 speed);

/** Oscillating triangle centre, three vertex offsets, and cyclic colour phase. */
typedef struct {
    ProceduralPointOscillator center;      /*!< Centre oscillator, initialised at speed one. */
    ProceduralPointOscillator vertices[3]; /*!< Vertex oscillators, initialised at speed 0.5. */
    s32 colorPhase;                        /*!< Tick phase normally wrapped at 512. */
} AnimatedTriangleState;

/** Number of ticks before a triangle colour phase repeats. */
#define ANIMATED_TRIANGLE_COLOR_PERIOD 512U

#endif
