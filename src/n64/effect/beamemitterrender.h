#ifndef XG1_N64_BEAMEMITTERRENDER_H
#define XG1_N64_BEAMEMITTERRENDER_H

/**
 * @file
 * Field texture, display list, and scales of the deployable beam emitter renderer.
 */

#include "n64/effect/areaexplosion.h"
#include "n64/effect/beamemitter.h"

/** Field texture layout, texture-coordinate scale, opacity, and display-list extent. */
enum {
    BEAM_EMITTER_FIELD_TEXTURE_WIDTH = 32,     /*!< Texels per row of the I4 field image. */
    BEAM_EMITTER_FIELD_TEXTURE_HEIGHT = 32,    /*!< Rows of the I4 field image. */
    BEAM_EMITTER_FIELD_TEXTURE_MASK = 5,       /*!< Logarithmic wrap extent for both axes. */
    BEAM_EMITTER_FIELD_TEXTURE_SCALE = 0x1000, /*!< S and T scale in unsigned 0.16 units. */
    BEAM_EMITTER_FIELD_TEXTURE_HALF_TEXEL = 2, /*!< Quarter texels removed from the tile extent. */
    BEAM_EMITTER_FIELD_OPACITY = 255,          /*!< Primitive alpha of the field. */
    BEAM_EMITTER_FIELD_SETUP_COMMANDS = 14     /*!< Field list commands including the end marker. */
};

/**
 * Horizontal field scale per world unit of radius, one divided by 236.
 * @ghidraAddress USA: 0x8009c360
 */
#define BEAM_EMITTER_FIELD_RADIUS_SCALE 0.00423728813559322
/** Vertical scale of the field geometry. */
#define BEAM_EMITTER_FIELD_HEIGHT_SCALE 0.5f

/**
 * Field material and geometry list, appended after the field colour.
 * @ghidraAddress USA: 0x80107850
 */
extern Gfx g_adBeamEmitterFieldSetup[BEAM_EMITTER_FIELD_SETUP_COMMANDS];
/**
 * Packed 32 by 32 I4 field image, scrolled by the rotation and the radius.
 * @ghidraAddress USA: 0x8014f240
 */
extern u8 g_abBeamEmitterFieldTexture[BEAM_EMITTER_FIELD_TEXTURE_WIDTH *
                                      BEAM_EMITTER_FIELD_TEXTURE_HEIGHT / 2];

/** Draw the emitter and build its field display list for the current graphics bank.
 * Expanding and active emitters add a reflected field to the alternate display list.
 * @param camera Current view used for positioning and reflection.
 * @param object Emitter with initialised geometry, lighting, and field state.
 * @param bufferIndex Current graphics bank for light sets, matrices, and reflections.
 * @ghidraAddress USA: 0x800b5650
 */
void RenderDeployableBeamEmitter(RacerCameraState *camera,
                                 DeployableBeamEmitterPrefixCandidate *object,
                                 s32 bufferIndex);

#endif
