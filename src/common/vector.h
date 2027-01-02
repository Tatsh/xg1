#ifndef XG1_VECTOR_H
#define XG1_VECTOR_H

/**
 * @file
 * Three-component vector arithmetic (cross and dot products, lengths, and normalisation) and the
 * gravity record.
 */

#include "ultratypes.h"

/** Gravity record copied in full during portal transfer.
 * The meaning of its leading word remains to be recovered.
 */
typedef struct {
    s32 unrecoveredLightingTail[1]; /*!< Reset to one; remaining header semantics are unfinished. */
    f32 acceleration[3];            /*!< World-space X, Y, and Z gravitational acceleration. */
} GravityVectorCandidate;

/** ROM value written to the leading word of a new gravity record. */
enum { GRAVITY_VECTOR_INITIAL_WORD = 1 /*!< Initial leading-word value. */ };

/** Original downward acceleration used when initialising a gravity record.
 * @ghidraAddress USA: 0x8004b998
 */
extern const f32 g_flInitialGravityY;

/** Initialise a gravity record with the original downward acceleration.
 * @param gravity Writable complete sixteen-byte gravity record.
 * @ghidraAddress USA: 0x8004e320
 */
void InitializeGravityVector(GravityVectorCandidate *gravity);

/** Calculate the cross product of the two triangle edges that start at the first vertex.
 * The product is not normalised.
 * @param first Readable first vertex.
 * @param second Readable second vertex; the first edge runs from first to second.
 * @param third Readable third vertex; the second edge runs from first to third.
 * @param result Writable three-component cross product of the first and second edges.
 * @ghidraAddress USA: 0x8005587c
 */
void CalculateFloatTriangleCrossProduct(f32 first[3], f32 second[3], f32 third[3], f32 result[3]);

/** Divide a three-component vector by its length without checking for a zero length.
 * @param x Writable X component.
 * @param y Writable Y component.
 * @param z Writable Z component.
 * @ghidraAddress USA: 0x80054668
 */
void NormalizeVectorComponentsUnchecked(f32 *x, f32 *y, f32 *z);

/** Normalize a three-component vector, clearing it when its length is below 0.001.
 * @param x Writable X component.
 * @param y Writable Y component.
 * @param z Writable Z component.
 * @pre All component pointers are valid; components may alias, so writes occur in X/Y/Z order.
 * @ghidraAddress USA: 0x800546b0
 */
void NormalizeVectorComponentsOrZero(f32 *x, f32 *y, f32 *z);

/** Minimum length for nonzero three-component float normalisation (0.001).
 * @ghidraAddress USA: 0x8004bc10
 */
extern const f64 g_dVectorMinimumNormalizableLength;

/**
 * Calculate a double-precision vector length with a single-precision square root.
 * @param x X component.
 * @param y Y component.
 * @param z Z component.
 * @return Length rounded through single precision before conversion to double.
 * @ghidraAddress USA: 0x800f7488
 */
f64 CalculateDoubleVectorLengthWithFloatSqrt(f64 x, f64 y, f64 z);

/** Normalise a double-precision vector, or replace it with the forward vector (0,0,1).
 * The squared length is computed in double precision and its square root in single precision.
 * Lengths not strictly above g_dVectorNormalizationMinimumLength select the fallback.
 * @param x Writable X component.
 * @param y Writable Y component.
 * @param z Writable Z component.
 * @ghidraAddress USA: 0x800f74b4
 */
void NormalizeVectorComponentsWithForwardFallback(f64 *x, f64 *y, f64 *z);

/** Length at or below which NormalizeVectorComponentsWithForwardFallback uses its fallback.
 * @ghidraAddress USA: 0x8009ec18
 */
extern const f64 g_dVectorNormalizationMinimumLength;

/** Numerator of the reciprocal length in NormalizeVectorComponentsWithForwardFallback.
 * @ghidraAddress USA: 0x8009ec20
 */
extern const f64 g_dVectorNormalizationUnit;

/** Z component of the fallback vector of NormalizeVectorComponentsWithForwardFallback.
 * @ghidraAddress USA: 0x8009ec28
 */
extern const f64 g_dVectorForwardFallbackZ;

/** Calculate the dot product of two three-component vectors.
 * @param first First readable vector.
 * @param second Second readable vector.
 * @return Sum of the products of the X, Y, and Z components.
 * @ghidraAddress USA: 0x800559e8
 */
f32 DotProduct3(const f32 first[3], const f32 second[3]);

/** Calculate the dot product of two track collision vectors.
 * The ROM has this separate entry with the same arithmetic as DotProduct3.
 * @param first First readable vector.
 * @param second Second readable vector.
 * @return Sum of the products of the X, Y, and Z components.
 * @ghidraAddress USA: 0x800ae7f8
 */
f32 DotTrackCollisionVectors(const f32 first[3], const f32 second[3]);

/** Compute the cross product, using the X axis if it degenerates to the zero vector.
 * Stores X, then Y, then Z; overlapping arguments can affect later component reads.
 * @param left First readable three-component vector.
 * @param right Second readable three-component vector.
 * @param result Writable three-component result; zero output becomes positive X.
 * @pre All three vector objects are accessible throughout the ordered writes.
 * @ghidraAddress USA: 0x8005593c
 */
void CrossProductWithXAxisFallback(f32 left[3], f32 right[3], f32 result[3]);

/** Unit X value used for a degenerate cross product.
 * @ghidraAddress USA: 0x8004bc78
 */
extern const f32 g_flDegenerateCrossProductX;

/**
 * Calculate the double-precision cross product of two three-component vectors.
 * @param ax First vector X component.
 * @param ay First vector Y component.
 * @param az First vector Z component.
 * @param bx Second vector X component.
 * @param by Second vector Y component.
 * @param bz Second vector Z component.
 * @param outX Writable result X component.
 * @param outY Writable result Y component.
 * @param outZ Writable result Z component.
 * @pre Output pointers are valid.
 * @ghidraAddress USA: 0x800f754c
 */
void CalculateCrossProduct3(
    f64 ax, f64 ay, f64 az, f64 bx, f64 by, f64 bz, f64 *outX, f64 *outY, f64 *outZ);

#endif
