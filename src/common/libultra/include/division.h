#ifndef XG1_DIVISION_H
#define XG1_DIVISION_H

/**
 * @file
 * SDK quotient and remainder division of long and long long integers.
 */

/** Quotient and remainder of a long division. */
typedef struct {
    long quot; /*!< Quotient, rounded toward zero. */
    long rem;  /*!< Remainder, with the sign of the numerator. */
} ldiv_t;

/** Quotient and remainder of a long long division. */
typedef struct {
    long long quot; /*!< Quotient, rounded toward zero. */
    long long rem;  /*!< Remainder, with the sign of the numerator. */
} lldiv_t;

/** Divide two long long integers and return the quotient and remainder.
 * A negative quotient with a positive remainder is adjusted by one toward positive infinity.
 * @param numerator Dividend.
 * @param denominator Nonzero divisor.
 * @return The quotient and the remainder of numerator minus denominator times the quotient.
 * @ghidraAddress USA: 0x80093100
 */
lldiv_t lldiv(long long numerator, long long denominator);

/** Divide two long integers and return the quotient and remainder.
 * A negative quotient with a positive remainder is adjusted by one toward positive infinity.
 * @param numerator Dividend.
 * @param denominator Nonzero divisor.
 * @return The quotient and the remainder of numerator minus denominator times the quotient.
 * @ghidraAddress USA: 0x80093200
 */
ldiv_t ldiv(long numerator, long denominator);

#endif
