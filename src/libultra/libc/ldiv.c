#include "division.h"

lldiv_t lldiv(long long numerator, long long denominator) {
    lldiv_t result;

    result.quot = numerator / denominator;
    result.rem = numerator - denominator * result.quot;
    if (result.quot < 0 && result.rem > 0) {
        result.quot++;
        result.rem -= denominator;
    }
    return result;
}

ldiv_t ldiv(long numerator, long denominator) {
    ldiv_t result;

    result.quot = numerator / denominator;
    result.rem = numerator - denominator * result.quot;
    if (result.quot < 0 && result.rem > 0) {
        result.quot++;
        result.rem -= denominator;
    }
    return result;
}
