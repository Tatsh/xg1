#include "memory.h"
#include "xstdio.h"

static void _Putfld(_Pft *field, char code, va_list *arguments, char *buffer) {
    field->n0 = field->nz0 = field->n1 = field->nz1 = field->n2 = field->nz2 = 0;
    switch (code) {
    case 'c':
        buffer[field->n0++] = va_arg(*arguments, int);
        break;
    case 'd':
    case 'i':
        if (field->qual == 'l') {
            field->v.sll = va_arg(*arguments, long);
        } else if (field->qual == 'L') {
            field->v.sll = va_arg(*arguments, s64);
        } else {
            field->v.sll = va_arg(*arguments, int);
        }
        if (field->qual == 'h') {
            field->v.sll = (s16)field->v.sll;
        }
        if (field->v.sll < 0) {
            buffer[field->n0++] = '-';
        } else if (field->flags & PRINTF_FLAG_PLUS) {
            buffer[field->n0++] = '+';
        } else if (field->flags & PRINTF_FLAG_SPACE) {
            buffer[field->n0++] = ' ';
        }
        field->s = buffer + field->n0;
        _Litob(field, code);
        break;
    case 'o':
    case 'u':
    case 'x':
    case 'X':
        if (field->qual == 'l') {
            field->v.sll = va_arg(*arguments, long);
        } else if (field->qual == 'L') {
            field->v.sll = va_arg(*arguments, s64);
        } else {
            field->v.sll = va_arg(*arguments, int);
        }
        if (field->qual == 'h') {
            field->v.ull = (u16)field->v.ull;
        } else if (field->qual == 0) {
            field->v.ull = (u32)field->v.ull;
        }
        if (field->flags & PRINTF_FLAG_ALTERNATE) {
            buffer[field->n0++] = '0';
            if (code == 'x' || code == 'X') {
                buffer[field->n0++] = code;
            }
        }
        field->s = buffer + field->n0;
        _Litob(field, code);
        break;
    case 'e':
    case 'E':
    case 'f':
    case 'g':
    case 'G':
        if (field->qual == 'L') {
            field->v.ld = va_arg(*arguments, long double);
        } else {
            field->v.ld = va_arg(*arguments, double);
        }
        if (field->v.words[0] & PRINTF_FLOAT_SIGN_MASK) {
            buffer[field->n0++] = '-';
        } else if (field->flags & PRINTF_FLAG_PLUS) {
            buffer[field->n0++] = '+';
        } else if (field->flags & PRINTF_FLAG_SPACE) {
            buffer[field->n0++] = ' ';
        }
        field->s = buffer + field->n0;
        _Ldtob(field, code);
        break;
    case 'n':
        if (field->qual == 'h') {
            *va_arg(*arguments, s16 *) = field->nchar;
        } else if (field->qual == 'l') {
            *va_arg(*arguments, long *) = field->nchar;
        } else if (field->qual == 'L') {
            *va_arg(*arguments, s64 *) = field->nchar;
        } else {
            *va_arg(*arguments, int *) = field->nchar;
        }
        break;
    case 'p':
        field->v.sll = (long)va_arg(*arguments, void *);
        field->s = buffer + field->n0;
        _Litob(field, 'x');
        break;
    case 's':
        field->s = va_arg(*arguments, char *);
        field->n1 = strlen(field->s);
        if (field->prec >= 0 && field->prec < field->n1) {
            field->n1 = field->prec;
        }
        break;
    case '%':
        buffer[field->n0++] = '%';
        break;
    default:
        buffer[field->n0++] = code;
        break;
    }
}

#define PRINTF_PUT(source, count)                                                                  \
    if ((count) > 0) {                                                                             \
        if ((destination = output(destination, (const u8 *)(source), (count))) != 0) {             \
            field.nchar += (count);                                                                \
        } else {                                                                                   \
            return field.nchar;                                                                    \
        }                                                                                          \
    }

#define PRINTF_PAD(source, count)                                                                  \
    if ((count) > 0) {                                                                             \
        s32 remaining;                                                                             \
        s32 amount;                                                                                \
        for (remaining = (count); remaining > 0; remaining -= amount) {                            \
            amount = sizeof(g_szPrintfSpaces) - 1 < remaining ? sizeof(g_szPrintfSpaces) - 1 :     \
                                                                remaining;                         \
            PRINTF_PUT(source, amount);                                                            \
        }                                                                                          \
    }

s32 _Printf(FormatOutputCallback output, u8 *destination, const char *format, va_list arguments) {
    static const char qualifiers[] = "hlL";
    static const char flagCharacters[] = " +-#0";
    static const u32 flagBits[] = {PRINTF_FLAG_SPACE,
                                   PRINTF_FLAG_PLUS,
                                   PRINTF_FLAG_LEFT,
                                   PRINTF_FLAG_ALTERNATE,
                                   PRINTF_FLAG_ZERO,
                                   PRINTF_FLAG_NONE};
    _Pft field;
    const char *next;
    const char *flag;
    s32 length;
    char buffer[PRINTF_FIELD_BUFFER_BYTES];
    s32 code;

    for (field.nchar = 0;; format = next) {
        for (next = format; (code = *next) != 0 && code != '%'; next++) {
        }
        length = next - format;
        PRINTF_PUT(format, length);
        if (code == 0) {
            return field.nchar;
        }
        next++;
        field.flags = 0;
        while ((flag = strchr(flagCharacters, *next)) != 0) {
            field.flags |= flagBits[flag - flagCharacters];
            next++;
        }
        if (*next == '*') {
            field.width = va_arg(arguments, int);
            next++;
            if (field.width < 0) {
                field.width = -field.width;
                field.flags |= PRINTF_FLAG_LEFT;
            }
        } else {
            for (field.width = 0; *next >= '0' && *next <= '9'; next++) {
                if (field.width < PRINTF_DIGIT_ACCUMULATION_LIMIT) {
                    field.width = field.width * PRINTF_DECIMAL_BASE + *next - '0';
                }
            }
        }
        if (*next != '.') {
            field.prec = -1;
        } else if (*++next == '*') {
            field.prec = va_arg(arguments, int);
            next++;
        } else {
            for (field.prec = 0; *next >= '0' && *next <= '9'; next++) {
                if (field.prec < PRINTF_DIGIT_ACCUMULATION_LIMIT) {
                    field.prec = field.prec * PRINTF_DECIMAL_BASE + *next - '0';
                }
            }
        }
        if (strchr(qualifiers, *next) != 0) {
            field.qual = *next++;
        } else {
            field.qual = 0;
        }
        if (field.qual == 'l' && *next == 'l') {
            field.qual = 'L';
            next++;
        }
        _Putfld(&field, *next, &arguments, buffer);
        field.width -= field.n0 + field.nz0 + field.n1 + field.nz1 + field.n2 + field.nz2;
        if (!(field.flags & PRINTF_FLAG_LEFT)) {
            PRINTF_PAD(g_szPrintfSpaces, field.width);
        }
        PRINTF_PUT(buffer, field.n0);
        PRINTF_PAD(g_szPrintfZeros, field.nz0);
        PRINTF_PUT(field.s, field.n1);
        PRINTF_PAD(g_szPrintfZeros, field.nz1);
        PRINTF_PUT(field.s + field.n1, field.n2);
        PRINTF_PAD(g_szPrintfZeros, field.nz2);
        if (field.flags & PRINTF_FLAG_LEFT) {
            PRINTF_PAD(g_szPrintfSpaces, field.width);
        }
        next++;
    }
}
