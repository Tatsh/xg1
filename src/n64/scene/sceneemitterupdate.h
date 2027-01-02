#ifndef XG1_N64_SCENEEMITTERUPDATE_H
#define XG1_N64_SCENEEMITTERUPDATE_H

/**
 * @file
 * Shared particle drift and the per-frame update of eight-particle scene emitters.
 */

#include "n64/scene/sceneemitter.h"

/**
 * Shared XYZ displacement supplied by the random-drift scene object.
 * Initialisation clears all three components. The drift updater approaches independently
 * selected X and Z targets; Y approaches its stored target as well. Emitters add this vector
 * times fieldInfluence only during steady and fade-out phases with positive fieldInfluence.
 * @ghidraAddress USA: 0x801806e0
 */
extern f32 g_adSceneParticleDrift[3];

/**
 * Advance eight particles, then advance the emitter's two texture coordinates.
 * Waiting decrements an unsigned halfword delay and activates only at exactly zero.
 * Activation resets angle, opacity, colour weight, and phase ticks, then selects angular
 * speed from 100 through 199 with a random sign. Fade-in moves and interpolates opacity
 * from zero to 255; the halfword weight rises by 128 and must equal 4096 to enter steady.
 * Steady lasts 32 updates after normal activation. Steady and fade-out increase radius by
 * one and add positive-scaled shared drift after the emitter velocity. Fade-out interpolates
 * opacity above weight 3072, increases colour weight and phase ticks by 20, and resets at
 * a wrapped phase weight of at least 4096. Reset clears position, restores radius 100,
 * and sets a one-update wait. Every phase, including invalid values, subtracts angular
 * velocity from angle with halfword wrapping. Texture S and T advance by one and two
 * modulo 16384. Vertex banks and the render-frame cache are untouched.
 * @param object Writable complete emitter allocation with eight particle records.
 * @param previous Previous scene object supplied by list traversal; unused and may be null.
 * @pre Motion inputs and intermediate floating-point arithmetic are finite. Ordinary phase
 * progression starts from constructor delays or updater resets. Arbitrary halfword counters
 * retain original wrap and exact-equality behaviour rather than being clamped.
 * @ghidraAddress USA: 0x800b27f8
 */
void UpdateEightParticleSceneEmitter(EightParticleSceneEmitter *object, SceneObject *previous);

#endif
