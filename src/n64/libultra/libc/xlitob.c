#include "common/libultra/include/division.h"
#include "common/libultra/include/memory.h"
#include "n64/libultra/include/xstdio.h"

enum { PRINTF_INTEGER_BUFFER_BYTES = 24, PRINTF_OCTAL_BASE = 8, PRINTF_HEXADECIMAL_BASE = 16 };

void _Litob(_Pft *field, char code) {
    char buffer[PRINTF_INTEGER_BUFFER_BYTES];
    const char *digits = code == 'X' ? g_szPrintfDigitsUpper : g_szPrintfDigitsLower;
    s32 base = code == 'o' ?
                   PRINTF_OCTAL_BASE :
                   (code != 'x' && code != 'X' ? PRINTF_DECIMAL_BASE : PRINTF_HEXADECIMAL_BASE);
    s32 index = PRINTF_INTEGER_BUFFER_BYTES;
    u64 magnitude = field->v.sll;

    if ((code == 'd' || code == 'i') && field->v.sll < 0) {
        magnitude = -magnitude;
    }
    if (magnitude != 0 || field->prec != 0) {
        buffer[--index] = digits[magnitude % base];
    }
    field->v.sll = magnitude / base;
    while (field->v.sll > 0 && index > 0) {
        lldiv_t result = lldiv(field->v.sll, base);

        field->v.sll = result.quot;
        buffer[--index] = digits[result.rem];
    }
    field->n1 = PRINTF_INTEGER_BUFFER_BYTES - index;
    memcpy(field->s, buffer + index, field->n1);
    if (field->n1 < field->prec) {
        field->nz0 = field->prec - field->n1;
    }
    if (field->prec < 0 &&
        (field->flags & (PRINTF_FLAG_ZERO | PRINTF_FLAG_LEFT)) == PRINTF_FLAG_ZERO) {
        index = (s32)((u32)field->width - (u32)field->n0 - (u32)field->nz0 - (u32)field->n1);
        if (index > 0) {
            field->nz0 = (s32)((u32)field->nz0 + (u32)index);
        }
    }
}
