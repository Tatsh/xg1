#ifndef XG1_GU_H
#define XG1_GU_H

/**
 * @file
 * SDK graphics utility routines that build RSP fixed-point matrices for viewing, projection,
 * rotation, scaling, and translation, and convert between fixed-point and float matrices.
 */

#include "common/libultra/include/gu.h"
#include "gbi.h"

/** ROM degrees-to-radians multiplier, IEEE-754 value 0x3c8efa35.
 * @ghidraAddress USA: 0x8004c868
 */
extern const f32 g_flGuRotateDegreesToRadiansConstant;

/** Writable SDK degrees-to-radians multiplier refreshed by each guRotateF call.
 * @ghidraAddress USA: 0x8015f398
 */
extern f32 g_flGuRotateDegreesToRadians;

/** Layout constants for split RSP signed 16.16 matrices. */
enum {
    GU_MTX_FRACTION_BITS = 16, /*!< Number of fractional bits per fixed-point matrix element. */
    GU_MTX_HALF_WORDS = 8      /*!< Number of words in each integer or fractional matrix half. */
};

/** Mask selecting the integer half of a signed 16.16 element. */
#define GU_MTX_INTEGER_MASK 0xffff0000U
/** Mask selecting the fractional half of a signed 16.16 element. */
#define GU_MTX_FRACTION_MASK 0xffffU
/**
 * Convert a floating-point value to signed 16.16 with truncation towards zero.
 * @param value Value representable as signed 16.16; evaluated once.
 * @return Signed 32-bit fixed-point value.
 */
#define FTOFIX32(value) ((s32)((value) * (f32)(1U << GU_MTX_FRACTION_BITS)))

/**
 * Build an orientation matrix from a direction vector and roll angle.
 *
 * Matrices use the split RSP signed 16.16 representation.
 * The third basis row is the negated unit direction. A direction parallel to the Y axis
 * produces an identity matrix. A zero direction is invalid.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] angle Roll angle in degrees.
 * @param[in] x X component of the nonzero direction vector.
 * @param[in] y Y component of the nonzero direction vector.
 * @param[in] z Z component of the nonzero direction vector.
 * @ghidraAddress USA: 0x8007c5b0
 */
void guAlign(u32 matrix[16], f32 angle, f32 x, f32 y, f32 z);

/**
 * Build a viewing matrix from eye, target, and up vectors.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] eyeX X component of the eye position.
 * @param[in] eyeY Y component of the eye position.
 * @param[in] eyeZ Z component of the eye position.
 * @param[in] targetX X component of the view target.
 * @param[in] targetY Y component of the view target.
 * @param[in] targetZ Z component of the view target.
 * @param[in] upX X component of the up direction.
 * @param[in] upY Y component of the up direction.
 * @param[in] upZ Z component of the up direction.
 * @pre Viewing axes and clipping ranges must define a nondegenerate transformation.
 * @ghidraAddress USA: 0x8007ca68
 */
void guLookAt(u32 matrix[16],
              f32 eyeX,
              f32 eyeY,
              f32 eyeZ,
              f32 targetX,
              f32 targetY,
              f32 targetZ,
              f32 upX,
              f32 upY,
              f32 upZ);

/**
 * Build a viewing matrix and RSP reflection vectors.
 *
 * Normalisation uses a single-precision square root and a double-precision reciprocal narrowed
 * to single precision. Right and corrected up axes are multiplied by 128 in double precision,
 * capped at 127, truncated towards zero, and stored as signed bytes without a lower clamp.
 * Both colour slots and their colour-padding bytes are written. Direction-padding and union
 * tail bytes are unchanged. Matrix translation uses the negative eye dot product with each axis.
 * @param[out] matrix Writable four-by-four matrix of single-precision values.
 * @param[out] reflection Writable 32-byte pair of RSP reflection vectors, aligned to eight bytes.
 * @param[in] eyeX X component of the eye position.
 * @param[in] eyeY Y component of the eye position.
 * @param[in] eyeZ Z component of the eye position.
 * @param[in] targetX X component of the view target.
 * @param[in] targetY Y component of the view target.
 * @param[in] targetZ Z component of the view target.
 * @param[in] upX X component of the up direction.
 * @param[in] upY Y component of the up direction.
 * @param[in] upZ Z component of the up direction.
 * @pre Matrix and reflection storage do not overlap. Eye and target differ, and the supplied up
 * vector is not parallel to the viewing direction. Arithmetic is finite with nonzero lengths.
 * @ghidraAddress USA: 0x8007cae0
 */
void guLookAtReflectF(f32 matrix[4][4],
                      LookAt *reflection,
                      f32 eyeX,
                      f32 eyeY,
                      f32 eyeZ,
                      f32 targetX,
                      f32 targetY,
                      f32 targetZ,
                      f32 upX,
                      f32 upY,
                      f32 upZ);

/**
 * Build a viewing matrix and RSP reflection vectors.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[out] reflection Writable pair of RSP look-at vectors for reflection mapping.
 * @param[in] eyeX X component of the eye position.
 * @param[in] eyeY Y component of the eye position.
 * @param[in] eyeZ Z component of the eye position.
 * @param[in] targetX X component of the view target.
 * @param[in] targetY Y component of the view target.
 * @param[in] targetZ Z component of the view target.
 * @param[in] upX X component of the up direction.
 * @param[in] upY Y component of the up direction.
 * @param[in] upZ Z component of the up direction.
 * @pre Viewing axes and clipping ranges must define a nondegenerate transformation.
 * @ghidraAddress USA: 0x8007cf20
 */
void guLookAtReflect(Mtx *matrix,
                     LookAt *reflection,
                     f32 eyeX,
                     f32 eyeY,
                     f32 eyeZ,
                     f32 targetX,
                     f32 targetY,
                     f32 targetZ,
                     f32 upX,
                     f32 upY,
                     f32 upZ);

/**
 * Build an orthographic projection matrix.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] left Left clipping plane coordinate.
 * @param[in] right Right clipping plane coordinate.
 * @param[in] bottom Bottom clipping plane coordinate.
 * @param[in] top Top clipping plane coordinate.
 * @param[in] nearPlane Near clipping plane distance.
 * @param[in] farPlane Far clipping plane distance.
 * @param[in] scale Uniform matrix scale factor.
 * @pre Viewing axes and clipping ranges must define a nondegenerate transformation.
 * @ghidraAddress USA: 0x8007d6c4
 */
void guOrtho(u32 matrix[16],
             f32 left,
             f32 right,
             f32 bottom,
             f32 top,
             f32 nearPlane,
             f32 farPlane,
             f32 scale);

/**
 * Build a matrix with rotation, uniform scale, and translation.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] roll Roll angle in degrees.
 * @param[in] pitch Pitch angle in degrees.
 * @param[in] yaw Yaw angle in degrees.
 * @param[in] scale Uniform matrix scale factor.
 * @param[in] x X translation in coordinate units.
 * @param[in] y Y translation in coordinate units.
 * @param[in] z Z translation in coordinate units.
 * @ghidraAddress USA: 0x8007e270
 */
void guPosition(u32 matrix[16], f32 roll, f32 pitch, f32 yaw, f32 scale, f32 x, f32 y, f32 z);

/**
 * Build a perspective projection matrix and optional normalisation value.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[out] normalization Optional perspective normalisation output; may be null.
 * @param[in] fieldOfView Vertical field of view in degrees.
 * @param[in] aspect Viewport width divided by height.
 * @param[in] nearPlane Near clipping plane distance.
 * @param[in] farPlane Far clipping plane distance.
 * @param[in] scale Uniform matrix scale factor.
 * @pre Viewing axes and clipping ranges must define a nondegenerate transformation.
 * @ghidraAddress USA: 0x8007d960
 */
void guPerspective(u32 matrix[16],
                   u16 *normalization,
                   f32 fieldOfView,
                   f32 aspect,
                   f32 nearPlane,
                   f32 farPlane,
                   f32 scale);

/**
 * Build a rotation matrix about an axis.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] angle Angle in degrees.
 * @param[in] x X component of the nonzero rotation axis.
 * @param[in] y Y component of the nonzero rotation axis.
 * @param[in] z Z component of the nonzero rotation axis.
 * @ghidraAddress USA: 0x8007db54
 */
void guRotate(u32 matrix[16], f32 angle, f32 x, f32 y, f32 z);

/**
 * Build a rotation matrix from roll, pitch, and yaw.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] roll Roll angle in degrees.
 * @param[in] pitch Pitch angle in degrees.
 * @param[in] yaw Yaw angle in degrees.
 * @ghidraAddress USA: 0x8007dcfc
 */
void guRotateRPY(u32 matrix[16], f32 roll, f32 pitch, f32 yaw);

/**
 * Build a matrix with independent axis scales.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] x X axis scale factor.
 * @param[in] y Y axis scale factor.
 * @param[in] z Z axis scale factor.
 * @ghidraAddress USA: 0x8007dda4
 */
void guScale(u32 matrix[16], f32 x, f32 y, f32 z);

/**
 * Build a translation matrix.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] x X translation in coordinate units.
 * @param[in] y Y translation in coordinate units.
 * @param[in] z Z translation in coordinate units.
 * @ghidraAddress USA: 0x8007e068
 */
void guTranslate(Mtx *matrix, f32 x, f32 y, f32 z);

/**
 * Convert a floating-point matrix to the split RSP signed 16.16 format.
 *
 * @param[in] source Source matrix with 16 elements.
 * @param[out] destination Destination matrix with storage for 16 elements.
 * @ghidraAddress USA: 0x8007cfa0
 */
void guMtxF2L(const f32 source[4][4], u32 destination[16]);

/**
 * Write an identity matrix.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @ghidraAddress USA: 0x8007d128
 */
void guMtxIdent(u32 matrix[16]);

/**
 * Convert a split RSP signed 16.16 matrix to floating point.
 *
 * @param[out] destination Destination matrix with storage for 16 elements.
 * @param[in] source Source matrix with 16 elements.
 * @ghidraAddress USA: 0x8007d158
 */
void guMtxL2F(f32 destination[4][4], const u32 source[16]);

/**
 * Transform a position by a matrix without perspective division.
 *
 * Matrices use the split RSP signed 16.16 representation.
 *
 * @param[in] matrix Input transformation matrix.
 * @param[in] x X coordinate of the input position.
 * @param[in] y Y coordinate of the input position.
 * @param[in] z Z coordinate of the input position.
 * @param[out] outX Writable transformed X coordinate.
 * @param[out] outY Writable transformed Y coordinate.
 * @param[out] outZ Writable transformed Z coordinate.
 * @ghidraAddress USA: 0x8007d420
 */
void guMtxXFML(const u32 matrix[16], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ);

/**
 * Multiply two matrices in argument order.
 *
 * @param[in] first Left operand matrix with 16 elements.
 * @param[in] second Right operand matrix with 16 elements.
 * @param[out] destination Destination matrix with storage for 16 elements.
 * @ghidraAddress USA: 0x8007d480
 */
void guMtxCatL(const u32 first[16], const u32 second[16], u32 destination[16]);

#endif
