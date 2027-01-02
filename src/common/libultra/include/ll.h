#ifndef XG1_LL_H
#define XG1_LL_H

/**
 * @file
 * SDK helpers for 64-bit integer shifts, multiplication, division, and remainders.
 */

#include "ultratypes.h"

/** Shift an unsigned sixty-four-bit value towards its least significant bit.
 * @param value Bit pattern to shift.
 * @param amount Shift count, zero through sixty-three.
 * @return Value shifted right with zero fill.
 * @ghidraAddress USA: 0x80091dc0
 */
u64 __ull_rshift(u64 value, u64 amount);

/** Compute an unsigned sixty-four-bit remainder using the compiler runtime ABI.
 * @param value Unsigned dividend.
 * @param divisor Nonzero unsigned divisor.
 * @return Remainder less than divisor.
 * @pre A zero divisor triggers the native runtime's division-by-zero trap.
 * @ghidraAddress USA: 0x80091dec
 */
u64 __ull_rem(u64 value, u64 divisor);

/** Divide unsigned sixty-four-bit values.
 * @param value Unsigned dividend.
 * @param divisor Nonzero unsigned divisor.
 * @return Unsigned quotient truncated towards zero.
 * @pre A zero divisor triggers the native runtime's division-by-zero trap.
 * @ghidraAddress USA: 0x80091e28
 */
u64 __ull_div(u64 value, u64 divisor);

/** Shift a sixty-four-bit pattern towards its most significant bit.
 * @param value Bit pattern interpreted as unsigned during the shift.
 * @param amount Shift count, zero through sixty-three.
 * @return Shifted low sixty-four bits, interpreted as signed with zero fill.
 * @ghidraAddress USA: 0x80091e64
 */
s64 __ll_lshift(s64 value, s64 amount);

/** Compute the SDK's mixed-sign remainder with unsigned division.
 * Convert the signed divisor to unsigned before division, then interpret the remainder's
 * sixty-four-bit representation as signed. A negative divisor is not a signed divisor here.
 * @param value Unsigned dividend, including a signed dividend's unchanged bit pattern.
 * @param divisor Nonzero divisor converted to its unsigned sixty-four-bit representation.
 * @return Unsigned remainder's bit pattern interpreted as a signed result.
 * @pre A zero divisor triggers the native runtime's division-by-zero trap.
 * @ghidraAddress USA: 0x80091e90
 */
s64 __ll_rem(u64 value, s64 divisor);

/** Divide signed sixty-four-bit values.
 * @param value Signed dividend.
 * @param divisor Nonzero signed divisor with a representable quotient.
 * @return Quotient truncated towards zero.
 * @pre Zero divisors and the minimum signed value divided by minus one trigger native traps.
 * @ghidraAddress USA: 0x80091ecc
 */
s64 __ll_div(s64 value, s64 divisor);

/** Multiply sixty-four-bit representations modulo two to the power of sixty-four.
 * @param first First signed operand, interpreted as an unsigned bit pattern.
 * @param second Second signed operand, interpreted as an unsigned bit pattern.
 * @return Product's low sixty-four bits interpreted as signed; overflow is discarded.
 * @ghidraAddress USA: 0x80091f28
 */
s64 __ll_mul(s64 first, s64 second);

/** Divide an unsigned 64-bit dividend by a 16-bit divisor and store both results.
 * The original IDO code sign-extends the halfword before unsigned division; callers must
 * supply a divisor below 0x8000 to obtain ordinary unsigned-16-bit arithmetic.
 * @param quotient Writable 64-bit quotient destination.
 * @param remainder Writable 64-bit remainder destination.
 * @param dividend Unsigned 64-bit dividend.
 * @param divisor Nonzero 16-bit divisor, with the original IDO sign-extension behaviour.
 * @pre Both destinations are valid; a zero divisor traps in the native runtime.
 * @ghidraAddress USA: 0x80091f58
 */
void __ull_divremi(u64 *quotient, u64 *remainder, u64 dividend, u16 divisor);

/** Compute a signed remainder whose nonzero result has the divisor's sign.
 * Adjust a truncating remainder by the divisor when their signs differ.
 * @param value Signed dividend.
 * @param divisor Nonzero signed divisor with a representable quotient.
 * @return Zero or a remainder with the divisor's sign and a smaller absolute magnitude.
 * @pre Zero divisors and the minimum signed value divided by minus one trigger native traps.
 * @ghidraAddress USA: 0x80091fb8
 */
s64 __ll_mod(s64 value, s64 divisor);

/** Shift a signed sixty-four-bit value towards its least significant bit.
 * @param value Signed value to shift.
 * @param amount Shift count, zero through sixty-three.
 * @return Arithmetic right shift with sign extension.
 * @ghidraAddress USA: 0x80092054
 */
s64 __ll_rshift(s64 value, s64 amount);

#endif
