#ifndef XG1_N64_MULTIPARTMODEL_H
#define XG1_N64_MULTIPARTMODEL_H

/**
 * @file
 * Rendering of the reflected three-part racer models that scene animation slots select.
 */

#include "n64/scene/animationmodel.h"

/** Model selection, random displacement, and segmented display-list indices. */
enum {
    MULTIPART_MODEL_SELECTED_KIND = 11,    /*!< Kind using the selected presentation model. */
    MULTIPART_MODEL_FIRST_FIXED_KIND = 12, /*!< First kind selecting a fixed model index. */
    MULTIPART_MODEL_COUNT = 10,            /*!< Loaded primary racer models. */
    MULTIPART_MODEL_RANDOM_BOUND = 256,    /*!< Exclusive bound for each displacement sample. */
    MULTIPART_MODEL_RANDOM_CENTER = 128,   /*!< Bias subtracted from each random sample. */
    MULTIPART_MODEL_FIRST_SEGMENT = 4,     /*!< First segment bound to the empty display list. */
    MULTIPART_MODEL_SECOND_SEGMENT = 6,    /*!< Second segment bound to the empty display list. */
    MULTIPART_MODEL_THIRD_SEGMENT = 7      /*!< Third segment bound to the empty display list. */
};

/** Full temporary model scale during displacement. @ghidraAddress USA: 0x8009eda8 */
#define MULTIPART_MODEL_TEMPORARY_SCALE 1.0
/** Multiplier centring the two chassis origins. @ghidraAddress USA: 0x8009edb0 */
#define MULTIPART_MODEL_ORIGIN_HALF 0.5f

/**
 * Ten relocated primary racer-model pointers loaded by LoadScenePresentationResources.
 * Kinds 12..21 select indices 0..9. Kind 11 selects the presentation model index.
 * The lowered assembly base at 0x8017abe8 does not establish a larger pointer array.
 * @ghidraAddress USA: 0x8017ac18
 */
extern RacerPhysicsModelCandidate *g_apSceneAnimationRacerModels[MULTIPART_MODEL_COUNT];
/**
 * Selected primary racer model, or a value at least ten for deferred special rendering.
 * @ghidraAddress USA: 0x8010dbc8
 */
extern s32 g_nSceneAnimationSelectedModel;
/**
 * Kind-11 slot retained for a later special render pass when the model index is at least ten.
 * @ghidraAddress USA: 0x8017ae9c
 */
extern SceneAnimationSlot *g_pDeferredSceneAnimationModel;

/**
 * Draw a reflected three-part primary racer model for an animation slot.
 * Reserve three scene matrices and a reflection record before selection or visibility rejection.
 * The transform helper reserves another scene matrix unless kind 11 defers before the call.
 * Nonzero-scale fixed models receive three temporary random displacements proportional to
 * one minus scale; the transform uses scale one. Position and scale are restored after the call,
 * including rejection. Kind 11 bypasses displacement and may defer its rendering.
 * The three chassis display lists use a common centring translation and two independent origins.
 * @param slot Writable full animation slot of kind 11..21 with valid model and orientation data.
 * @pre A kind-11 selection below ten is nonnegative. Model pointers and display lists are valid.
 * Reflection view axes are nondegenerate. Math is finite and fixed conversions fit signed 32 bits.
 * Graphics, matrix, and reflection buffers have capacity; the bank is zero or one.
 * @ghidraAddress USA: 0x800f9c60
 */
void RenderSceneAnimationMultipartModel(SceneAnimationSlot *slot);

#endif
