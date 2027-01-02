#ifndef XG1_N64_LIBULTRA_INCLUDE_MANTISSA_EXPONENT_H
#define XG1_N64_LIBULTRA_INCLUDE_MANTISSA_EXPONENT_H

/**
 * @file
 * Routines that scale a double by a power of two and split a double into its mantissa and
 * binary exponent.
 */

#include "common/libultra/include/ultratypes.h"

/** Multiply a double by a 32-bit integer power of two, leaving exponent zero unchanged.
 * @param value Input value.
 * @param exponent Shift count; the N64 shift uses its low five bits.
 * @return The scaled double, or the input when exponent is zero.
 * @ghidraAddress USA: 0x80086ae0
 */
f64 ScaleDoubleByIntegerPowerOfTwo(f64 value, s32 exponent);

/** Split a finite double into a signed mantissa and binary exponent by repeated scaling.
 * @param value Finite input, including zero.
 * @param exponent Writable exponent output; zero for a zero input.
 * @return Signed mantissa with magnitude in [0.5,1), or the original zero.
 * @ghidraAddress USA: 0x80086b08
 */
f64 ExtractDoubleMantissaExponent(f64 value, s32 *exponent);

#endif
