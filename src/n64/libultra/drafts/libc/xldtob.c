#include "n64/libultra/drafts/libc/xldtob.h"

#include "common/libultra/include/division.h"
#include "common/libultra/include/memory.h"

static void
AssemblePrintfFloatingField(_Pft *field, char code, char *digits, s16 significant, s16 exponent) {
    s32 total;

    if (significant <= 0) {
        digits = (char *)g_szPrintfFloatingZero;
        significant = 1;
    }
    if (code == 'f' || ((code == 'g' || code == 'G') &&
                        exponent >= PRINTF_FLOAT_GENERAL_MIN_EXPONENT && exponent < field->prec)) {
        ++exponent;
        if (code != 'f') {
            if (!(field->flags & PRINTF_FLAG_ALTERNATE) && significant < field->prec) {
                field->prec = significant;
            }
            field->prec -= exponent;
            if (field->prec < 0) {
                field->prec = 0;
            }
        }
        if (exponent <= 0) {
            field->s[field->n1++] = '0';
            if (field->prec > 0 || field->flags & PRINTF_FLAG_ALTERNATE) {
                field->s[field->n1++] = '.';
            }
            if (field->prec < -exponent) {
                exponent = -field->prec;
            }
            field->nz1 = -exponent;
            field->prec += exponent;
            if (field->prec < significant) {
                significant = field->prec;
            }
            field->n2 = significant;
            memcpy(field->s + field->n1, digits, significant);
            field->nz2 = field->prec - significant;
        } else if (significant < exponent) {
            memcpy(field->s + field->n1, digits, significant);
            field->n1 += significant;
            field->nz1 = exponent - significant;
            if (field->prec > 0 || field->flags & PRINTF_FLAG_ALTERNATE) {
                field->s[field->n1] = '.';
                ++field->n2;
            }
            field->nz2 = field->prec;
        } else {
            memcpy(field->s + field->n1, digits, exponent);
            field->n1 += exponent;
            significant -= exponent;
            if (field->prec > 0 || field->flags & PRINTF_FLAG_ALTERNATE) {
                field->s[field->n1++] = '.';
            }
            if (field->prec < significant) {
                significant = field->prec;
            }
            memcpy(field->s + field->n1, digits + exponent, significant);
            field->n1 += significant;
            field->nz1 = field->prec - significant;
        }
    } else {
        if (code == 'g' || code == 'G') {
            if (significant < field->prec) {
                field->prec = significant;
            }
            if (--field->prec < 0) {
                field->prec = 0;
            }
            code = code == 'g' ? 'e' : 'E';
        }
        field->s[field->n1++] = *digits++;
        if (field->prec > 0 || field->flags & PRINTF_FLAG_ALTERNATE) {
            field->s[field->n1++] = '.';
        }
        if (field->prec > 0) {
            --significant;
            if (field->prec < significant) {
                significant = field->prec;
            }
            memcpy(field->s + field->n1, digits, significant);
            field->n1 += significant;
            field->nz1 = field->prec - significant;
        }
        digits = field->s + field->n1;
        *digits++ = code;
        if (exponent >= 0) {
            *digits++ = '+';
        } else {
            exponent = -exponent;
            *digits++ = '-';
        }
        if (exponent >= PRINTF_FLOAT_EXPONENT_HUNDREDS) {
            if (exponent >= PRINTF_FLOAT_EXPONENT_THOUSANDS) {
                *digits++ = '0' + exponent / PRINTF_FLOAT_EXPONENT_THOUSANDS;
                exponent %= PRINTF_FLOAT_EXPONENT_THOUSANDS;
            }
            *digits++ = '0' + exponent / PRINTF_FLOAT_EXPONENT_HUNDREDS;
            exponent %= PRINTF_FLOAT_EXPONENT_HUNDREDS;
        }
        *digits++ = '0' + exponent / PRINTF_DECIMAL_BASE;
        exponent %= PRINTF_DECIMAL_BASE;
        *digits++ = '0' + exponent;
        field->n2 = digits - field->s - field->n1;
    }
    if ((field->flags & (PRINTF_FLAG_ZERO | PRINTF_FLAG_LEFT)) == PRINTF_FLAG_ZERO) {
        total = field->n0 + field->n1 + field->nz1 + field->n2 + field->nz2;
        if (total < field->width) {
            field->nz0 = field->width - total;
        }
    }
}

static s16 ClassifyPrintfFloatingValue(s16 *exponent, PrintfValue *value) {
    s16 binaryExponent;

    binaryExponent = (value->words[0] & PRINTF_FLOAT_EXPONENT_MASK) >> PRINTF_FLOAT_EXPONENT_SHIFT;
    if (binaryExponent == PRINTF_FLOAT_EXPONENT_SPECIAL) {
        *exponent = 0;
        return value->words[0] & PRINTF_FLOAT_MANTISSA_HEAD || value->words[1] || value->words[2] ||
                       value->words[3] ?
                   PRINTF_FLOAT_NAN :
                   PRINTF_FLOAT_INFINITY;
    } else if (binaryExponent > 0) {
        value->words[0] =
            (value->words[0] & PRINTF_FLOAT_SIGN_AND_MANTISSA) | PRINTF_FLOAT_UNIT_EXPONENT;
        *exponent = binaryExponent - PRINTF_FLOAT_EXPONENT_BIAS;
        return PRINTF_FLOAT_FINITE;
    } else if (binaryExponent < 0) {
        return PRINTF_FLOAT_NAN;
    } else {
        *exponent = 0;
        return PRINTF_FLOAT_ZERO;
    }
}

void _Ldtob(_Pft *field, char code) {
    char buffer[PRINTF_FIELD_BUFFER_BYTES];
    char *digits = buffer;
    long double value = field->v.ld;
    long double power;
    s16 exponent;
    s16 classification;
    s16 significant;
    s32 scale, powerIndex, wanted, available, i, roundedIndex;
    long chunk;
    ldiv_t divided;
    char roundDigit;

    if (field->prec < 0) {
        field->prec = PRINTF_FLOAT_DEFAULT_PRECISION;
    } else if (!field->prec && (code == 'g' || code == 'G')) {
        field->prec = 1;
    }
    classification = ClassifyPrintfFloatingValue(&exponent, &field->v);
    if (classification > 0) {
        memcpy(field->s,
               classification == PRINTF_FLOAT_NAN ? g_szPrintfNaN : g_szPrintfInfinity,
               field->n1 = PRINTF_FLOAT_SPECIAL_BYTES);
        return;
    }
    significant = 0;
    if (classification == PRINTF_FLOAT_ZERO) {
        exponent = 0;
    } else {
        powerIndex = 0;
        digits = buffer + 1;
        if (value < 0.0) {
            value = -value;
        }
        exponent = (exponent * PRINTF_FLOAT_LOG_NUMERATOR) / PRINTF_FLOAT_LOG_DENOMINATOR -
                   PRINTF_FLOAT_ESTIMATE_BIAS;
        if (exponent < 0) {
            scale = (PRINTF_FLOAT_SCALE_GROUP - 1 - exponent) & -PRINTF_FLOAT_SCALE_GROUP;
            exponent = -scale;
            for (; scale > 0; scale >>= 1, powerIndex++) {
                if (scale & 1) {
                    value *= g_adPrintfDecimalPowers[powerIndex];
                }
            }
        } else if (exponent > 0) {
            power = 1.0;
            powerIndex = 0;
            exponent &= -PRINTF_FLOAT_SCALE_GROUP;
            for (scale = exponent; scale > 0; scale >>= 1, powerIndex++) {
                if (scale & 1) {
                    power *= g_adPrintfDecimalPowers[powerIndex];
                }
            }
            value /= power;
        }
        wanted = field->prec + (code == 'f' ? exponent + PRINTF_FLOAT_FIXED_EXTRA_DIGITS :
                                              PRINTF_FLOAT_DEFAULT_PRECISION);
        if (wanted > PRINTF_FLOAT_MAX_DIGITS) {
            wanted = PRINTF_FLOAT_MAX_DIGITS;
        }
        buffer[0] = '0';
        for (; wanted > 0 && value > 0.0; digits += PRINTF_FLOAT_CHUNK_DIGITS) {
            chunk = value;
            wanted -= PRINTF_FLOAT_CHUNK_DIGITS;
            digits += PRINTF_FLOAT_CHUNK_DIGITS;
            if (wanted > 0) {
                value = (value - chunk) * PRINTF_FLOAT_CHUNK_BASE;
            }
            for (i = PRINTF_FLOAT_CHUNK_DIGITS; chunk > 0 && --i >= 0;) {
                divided = ldiv(chunk, PRINTF_DECIMAL_BASE);
                *--digits = '0' + divided.rem;
                chunk = divided.quot;
            }
            while (--i >= 0) {
                *--digits = '0';
            }
        }
        available = digits - buffer - 1;
        exponent += PRINTF_FLOAT_CHUNK_DIGITS - 1;
        for (digits = buffer + 1; *digits == '0'; digits++) {
            available--;
            exponent--;
        }
        significant = field->prec + (code == 'f'                ? exponent + 1 :
                                     code == 'e' || code == 'E' ? 1 :
                                                                  0);
        if (available < significant) {
            significant = available;
        }
        if (significant > 0) {
            roundDigit = significant < available && digits[significant] >= '5' ? '9' : '0';
            roundedIndex = significant - 1;
            while (digits[roundedIndex] == roundDigit) {
                significant--;
                roundedIndex--;
            }
            if (roundDigit == '9') {
                digits[roundedIndex]++;
            }
            if (roundedIndex < 0) {
                significant++;
                exponent++;
                digits--;
            }
        }
    }
    AssemblePrintfFloatingField(field, code, digits, significant, exponent);
}
