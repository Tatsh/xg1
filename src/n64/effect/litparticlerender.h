#ifndef XG1_N64_LITPARTICLERENDER_H
#define XG1_N64_LITPARTICLERENDER_H

/**
 * @file
 * Rotation and size constants and the renderer of lit track particles.
 */

#include "n64/effect/litparticleupdate.h"

/** RSP light count and light slots used by the emitter material. */
enum {
    LIT_PARTICLE_DIRECTIONAL_LIGHT_COUNT = 1, /*!< One directional light plus ambient. */
    LIT_PARTICLE_DIRECTIONAL_LIGHT_SLOT = 1,  /*!< Directional light's RSP light slot. */
    LIT_PARTICLE_AMBIENT_LIGHT_SLOT = 2       /*!< Ambient light's RSP light slot. */
};

/** Increase in particle size weight for each successive slot.
 * @ghidraAddress USA: 0x8009f1c8
 */
#define LIT_PARTICLE_SLOT_SIZE_STEP 0.0125
/** Size weight for slot zero, added before narrowing the weight to single precision.
 * @ghidraAddress USA: 0x8009f1d0
 */
#define LIT_PARTICLE_INITIAL_SIZE_WEIGHT 0.05
/** Roll degrees per product of active age and slot index.
 * @ghidraAddress USA: 0x8009f1d8
 */
#define LIT_PARTICLE_ROLL_RATE 0.7375
/** Pitch degrees per product of active age and slot index.
 * @ghidraAddress USA: 0x8009f1e0
 */
#define LIT_PARTICLE_PITCH_RATE 1.05
/** Yaw degrees per product of active age and slot index.
 * @ghidraAddress USA: 0x8009f1e8
 */
#define LIT_PARTICLE_YAW_RATE 0.7625

/** Render active particles inside the camera's distance and forward half-space tests.
 * Emit the shared lit-prop setup and the emitter's directional and ambient lights.
 * Cache farClipDistance as a float and target minus eye as the forward vector. Positive-age
 * particles render only when squared distance is strictly below squared clipping distance
 * and their eye-relative position has a strictly positive forward dot product.
 * Drawn particles reserve one matrix pair slot, load the selected bank's transform, and
 * submit the shared rotating model. Rotation uses the wrapping signed age-times-slot product.
 * Scale uses the slot weight narrowed to float before multiplication by emitter size.
 * Set wasVisible to one after drawing, or zero after either culling test. Inactive slots
 * retain their visibility value. Finish with a pipe synchronisation even when none draw.
 * @param camera Readable camera vectors and signed far-clipping distance.
 * @param sceneObject Writable emitter; particle visibility values are updated.
 * @param bank Matrix bank index, zero or one.
 * @pre Camera arithmetic, dot products, squared distances, and transform inputs are finite.
 * The scene matrix buffer has one free pair slot per visible particle. Graphics storage
 * accommodates five commands plus two per visible particle. Setup, model, and lights are valid.
 * @ghidraAddress USA: 0x80103108
 */
void RenderLitTrackParticles(WeaponRenderCameraCandidate *camera,
                             SceneObject *sceneObject,
                             s32 bank);

#endif
