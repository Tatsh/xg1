#ifndef XG1_DIVISION_H
#define XG1_DIVISION_H

typedef struct {
    long quot;
    long rem;
} ldiv_t;

typedef struct {
    long long quot;
    long long rem;
} lldiv_t;

/** @ghidraAddress USA: 0x80093100 */
lldiv_t lldiv(long long numerator, long long denominator);

/** @ghidraAddress USA: 0x80093200 */
ldiv_t ldiv(long numerator, long denominator);

#endif
