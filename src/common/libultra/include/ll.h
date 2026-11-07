#ifndef XG1_LL_H
#define XG1_LL_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80091dc0 */
u64 __ull_rshift(u64 value, u64 amount);

/** @ghidraAddress USA: 0x80091dec */
u64 __ull_rem_80091DEC(u64 value, u64 divisor);

/** @ghidraAddress USA: 0x80091e28 */
u64 __ull_div(u64 value, u64 divisor);

/** @ghidraAddress USA: 0x80091e64 */
s64 __ll_lshift(s64 value, s64 amount);

/** @ghidraAddress USA: 0x80091e90 */
u64 __ull_rem_80091E90(u64 value, u64 divisor);

/** @ghidraAddress USA: 0x80091ecc */
s64 __ll_div(s64 value, s64 divisor);

/** @ghidraAddress USA: 0x80091f28 */
s64 __ll_mul(s64 first, s64 second);

/** @ghidraAddress USA: 0x80091fb8 */
s64 __ll_mod(s64 value, s64 divisor);

/** @ghidraAddress USA: 0x80092054 */
s64 __ll_rshift(s64 value, s64 amount);

#endif
