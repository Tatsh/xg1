#ifndef XG1_COMMON_ANIMATIONINIT_H
#define XG1_COMMON_ANIMATIONINIT_H

/**
 * @file
 * Scene animation object descriptors, the constants of slot initialisation, and the routines that
 * assign a descriptor to a slot and initialise the slot.
 */

#include "common/animationorientation.h"

/** Twenty-byte animation object descriptor; resource offsets are relative to the data base.
 * Scalar keys occupy twelve bytes each. A single-key object has 24 motion bytes; multiple
 * keys have keyCount minus one 96-byte motion segments and eight-byte per-frame lookup records.
 */
typedef struct {
    u16 kind;     /*!< Kind copied into the slot's signed 16-bit kind storage. */
    u16 keyCount; /*!< Scalar key count; at least two selects curved motion and frame keys. */
    u32 scalarKeysOffset; /*!< Byte offset of the scalar-key array from the resource base. */
    u32 motionKeysOffset; /*!< Byte offset of fixed or curved motion keys from the resource base. */
    u32 frameKeysOffset;  /*!< Byte offset of frame keys; ignored when keyCount is below two. */
    u8 color[3];          /*!< Initial red, green, and blue rendering components. */
    SceneAnimationKindParameter kindParameter; /*!< Initial kind-specific rendering byte. */
} SceneAnimationSlotDescriptor;

/** Default forward Y component, exactly minus one.
 * @ghidraAddress USA: 0x8009eb00
 */
extern const f64 g_dAnimationInitialForwardY;
/** Initial position-curve coordinate conversion, exactly 1/256.
 * @ghidraAddress USA: 0x8009eb08
 */
extern const f64 g_dAnimationInitialCurvePositionScale;
/** Previous-position sample coordinate conversion, exactly 1/256.
 * @ghidraAddress USA: 0x8009eb10
 */
extern const f64 g_dAnimationInitialSamplePositionScale;
/** Previous-position sample curve-parameter conversion, exactly 1/65536.
 * @ghidraAddress USA: 0x8009eb18
 */
extern const f64 g_dAnimationInitialFrameFractionScale;
/** Fixed position coordinate conversion, exactly 1/256.
 * @ghidraAddress USA: 0x8009eb20
 */
extern const f64 g_dAnimationInitialFixedPositionScale;
/** Strict squared-displacement threshold for replacing the default forward, 0.001.
 * @ghidraAddress USA: 0x8009eb28
 */
extern const f64 g_dAnimationInitialDirectionMinimumSquared;

/** Activate a slot and resolve its resource keys, initial position, and forward displacement.
 * Copy kind, key count, colour, and the kind-specific byte; clear inactiveFrames. Resolve scalar
 * and motion keys, and frame keys only for counts of at least two. Default forward is
 * (0,-1,0). Fixed motion copies its position to current and previous positions, ignoring its
 * stored direction. Curved motion evaluates the first position curve at zero, then a frame-key
 * sample. Reflect that sample about the initial position to initialise previousPosition.
 * Replace forward with current minus previous only when its squared length is strictly above
 * 0.001; forward is not normalised. Other slot fields retain their previous bytes.
 * @param slot Writable complete animation slot, disjoint from descriptor and resource data.
 * @param descriptor Readable twenty-byte object record.
 * @param resourceBase Base used to resolve all three relative key offsets.
 * @param frameCount Positive values select frame-key index one; zero and negative values select
 * the supplied index unchanged. Unused for fixed motion.
 * @pre Resolved key storage includes all selected records. Curved motion has a complete first
 * position curve and a curve for the selected frame key. Nonpositive frame indices require
 * accessible preceding records when selected. Descriptor, keys, and arithmetic are valid for
 * EvaluateCubicBezierPosition. Pointer offsets remain within the resource allocation.
 * @ghidraAddress USA: 0x800f5ec0
 */
void InitializeSceneAnimationSlot(SceneAnimationSlot *slot,
                                  SceneAnimationSlotDescriptor *descriptor,
                                  u8 *resourceBase,
                                  s32 frameCount);

/** Assign a descriptor to one of the twenty-four slots in a complete animation owner.
 * Prefer an inactive slot of the same kind, then an inactive assigned slot with at least
 * nine inactive frames, then an inactive slot with a negative kind. Return without changes
 * when no slot qualifies. Initialise the selected slot and create or reuse its bound object.
 * Matching-kind reuse requests no new allocation; the other two passes request allocation.
 * @param state Prefix of the writable full owner allocation, including slots at byte offset 24.
 * @param descriptor Readable object descriptor supplied to slot initialisation.
 * @param resourceBase Animation data base used to resolve key offsets.
 * @pre The prefix declaration does not describe the full owner allocation and must not be used
 * to allocate or stride owners. All twenty-four slots exist, their state is initialised, and
 * selected keys satisfy InitializeSceneAnimationSlot. Bound-object services are available.
 * @ghidraAddress USA: 0x800f6148
 */
void AssignSceneAnimationSlot(SceneAnimationState *state,
                              SceneAnimationSlotDescriptor *descriptor,
                              u8 *resourceBase);

#endif
