#ifndef XG1_COMMON_GU_H
#define XG1_COMMON_GU_H

/**
 * @file
 * SDK floating-point matrix builders, the binary-angle sine, and the data that the routines read.
 */

#include "ultratypes.h"

/** Single-precision multiplier from degrees to radians for guRotateRPYF. */
#define GU_ROTATE_RPY_RADIANS_PER_DEGREE 0.017453292f

/** Writable SDK multiplier refreshed by guRotateRPYF.
 * @ghidraAddress USA: 0x8015f3a8
 */
extern f32 g_flGuRotateRPYRadiansPerDegree;

/** Binary-angle units and quarter-wave table resolution. */
enum {
    GU_QUARTER_TURN = 0x4000,  /*!< Binary-angle units in a quarter turn. */
    GU_SINE_TABLE_SIZE = 1024, /*!< Number of samples in the sine quarter-wave table. */
    GU_SINE_ANGLE_SHIFT = 4    /*!< Low angle bits discarded during table lookup. */
};

/**
 * Nonnegative sine quarter-wave samples scaled by 32767.
 * @ghidraAddress USA: 0x80099db8
 */
extern const s16 g_anSineQuarterWave[GU_SINE_TABLE_SIZE];

/**
 * Build an orientation matrix from a direction vector and roll angle.
 *
 * The third basis row is the negated unit direction. A direction parallel to the Y axis
 * produces an identity matrix. A zero direction is invalid.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] angle Roll angle in degrees.
 * @param[in] x X component of the nonzero direction vector.
 * @param[in] y Y component of the nonzero direction vector.
 * @param[in] z Z component of the nonzero direction vector.
 * @ghidraAddress USA: 0x8007c3f0
 */
void guAlignF(f32 matrix[4][4], f32 angle, f32 x, f32 y, f32 z);

/**
 * Build a viewing matrix from eye, target, and up vectors.
 * Initialise identity, normalise target minus eye with a negative reciprocal, then
 * normalise right as up cross look and corrected up as look cross right. Reciprocals
 * use double division by the single-precision square root before narrowing to float.
 * Store right, corrected up, and look as columns, with negative eye dot products in
 * the translation row. The final column is zero, zero, zero, and one.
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
 * @pre Eye and target differ, and up is not parallel to their difference. Intermediate
 * squared lengths are positive and finite. No degenerate-vector fallback is provided.
 * @ghidraAddress USA: 0x8007c7b0
 */
void guLookAtF(f32 matrix[4][4],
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
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] left Left clipping plane coordinate.
 * @param[in] right Right clipping plane coordinate.
 * @param[in] bottom Bottom clipping plane coordinate.
 * @param[in] top Top clipping plane coordinate.
 * @param[in] nearPlane Near clipping plane distance.
 * @param[in] farPlane Far clipping plane distance.
 * @param[in] scale Uniform matrix scale factor.
 * @pre Viewing axes and clipping ranges must define a nondegenerate transformation.
 * @ghidraAddress USA: 0x8007d570
 */
void guOrthoF(f32 matrix[4][4],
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
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] roll Roll angle in degrees.
 * @param[in] pitch Pitch angle in degrees.
 * @param[in] yaw Yaw angle in degrees.
 * @param[in] scale Uniform matrix scale factor.
 * @param[in] x X translation in coordinate units.
 * @param[in] y Y translation in coordinate units.
 * @param[in] z Z translation in coordinate units.
 * @ghidraAddress USA: 0x8007e0c0
 */
void guPositionF(f32 matrix[4][4], f32 roll, f32 pitch, f32 yaw, f32 scale, f32 x, f32 y, f32 z);

/**
 * Build a perspective projection matrix and optional normalisation value.
 *
 * Convert degrees with the SDK approximation 3.1415926 / 180 in double precision,
 * narrow to float, and divide cosine by sine of half the angle. Scale all 16 matrix
 * elements after construction. Normalisation uses the unscaled float sum of clipping
 * distances. Sums at most two produce 65535; larger sums produce the truncated
 * 131072 / sum in double precision, narrowed to 16 bits, with zero replaced by one.
 * A null normalisation pointer skips only normalisation output.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[out] normalization Optional perspective normalisation output; may be null.
 * @param[in] fieldOfView Vertical field of view in degrees.
 * @param[in] aspect Viewport width divided by height.
 * @param[in] nearPlane Near clipping plane distance.
 * @param[in] farPlane Far clipping plane distance.
 * @param[in] scale Uniform matrix scale factor.
 * @pre Matrix storage is writable, and optional normalisation storage does not overlap it.
 * Inputs and intermediates are finite, aspect and the sine of half the converted angle
 * are nonzero, and clipping distances differ. No degenerate-input fallback is provided.
 * @ghidraAddress USA: 0x8007d730
 */
void guPerspectiveF(f32 matrix[4][4],
                    u16 *normalization,
                    f32 fieldOfView,
                    f32 aspect,
                    f32 nearPlane,
                    f32 farPlane,
                    f32 scale);

/**
 * Build a rotation matrix about an axis.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] angle Angle in degrees.
 * @param[in] x X component of the nonzero rotation axis.
 * @param[in] y Y component of the nonzero rotation axis.
 * @param[in] z Z component of the nonzero rotation axis.
 * @ghidraAddress USA: 0x8007d9c0
 */
void guRotateF(f32 matrix[4][4], f32 angle, f32 x, f32 y, f32 z);

/**
 * Build a rotation matrix from roll, pitch, and yaw.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] roll Roll angle in degrees.
 * @param[in] pitch Pitch angle in degrees.
 * @param[in] yaw Yaw angle in degrees.
 * @ghidraAddress USA: 0x8007dbb0
 */
void guRotateRPYF(f32 matrix[4][4], f32 roll, f32 pitch, f32 yaw);

/**
 * Build a matrix with independent axis scales.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] x X axis scale factor.
 * @param[in] y Y axis scale factor.
 * @param[in] z Z axis scale factor.
 * @ghidraAddress USA: 0x8007dd50
 */
void guScaleF(f32 matrix[4][4], f32 x, f32 y, f32 z);

/**
 * Build a translation matrix.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @param[in] x X translation in coordinate units.
 * @param[in] y Y translation in coordinate units.
 * @param[in] z Z translation in coordinate units.
 * @ghidraAddress USA: 0x8007e020
 */
void guTranslateF(f32 matrix[4][4], f32 x, f32 y, f32 z);

/**
 * Look up the signed fixed-point sine of a binary angle.
 *
 * @param[in] angle Binary angle; 65536 units represent a full turn.
 * @return Signed sine amplitude scaled by 32767.
 * @ghidraAddress USA: 0x8007dfb0
 */
s16 sins(u16 angle);

/**
 * Look up the signed fixed-point cosine of a binary angle.
 *
 * @param[in] angle Binary angle; 65536 units represent a full turn.
 * @return Signed cosine amplitude scaled by 32767.
 * @ghidraAddress USA: 0x8007c780
 */
s16 coss(u16 angle);

/**
 * Write an identity matrix.
 *
 * @param[out] matrix Destination matrix with storage for 16 elements.
 * @ghidraAddress USA: 0x8007d0a0
 */
void guMtxIdentF(f32 matrix[4][4]);

/**
 * Compute a single-precision square root.
 *
 * @param[in] value Nonnegative value whose square root is required.
 * @return Square root, with exceptional inputs handled by floating-point hardware.
 * @ghidraAddress USA: 0x8007c600
 */
f32 sqrtf(f32 value);

/**
 * Normalise a nonzero vector in place.
 *
 * @param[in,out] x Writable X component of a nonzero vector.
 * @param[in,out] y Writable Y component of a nonzero vector.
 * @param[in,out] z Writable Z component of a nonzero vector.
 * @ghidraAddress USA: 0x8007d4e0
 */
void guNormalize(f32 *x, f32 *y, f32 *z);

/**
 * Transform a position by a matrix without perspective division.
 *
 * @param[in] matrix Input transformation matrix.
 * @param[in] x X coordinate of the input position.
 * @param[in] y Y coordinate of the input position.
 * @param[in] z Z coordinate of the input position.
 * @param[out] outX Writable transformed X coordinate.
 * @param[out] outY Writable transformed Y coordinate.
 * @param[out] outZ Writable transformed Z coordinate.
 * @ghidraAddress USA: 0x8007d210
 */
void guMtxXFMF(f32 matrix[4][4], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ);

/**
 * Multiply two matrices in argument order.
 *
 * @param[in] first Left operand matrix with 16 elements.
 * @param[in] second Right operand matrix with 16 elements.
 * @param[out] destination Destination matrix with storage for 16 elements.
 * @ghidraAddress USA: 0x8007d2b0
 */
void guMtxCatF(f32 first[4][4], f32 second[4][4], f32 destination[4][4]);

#endif
