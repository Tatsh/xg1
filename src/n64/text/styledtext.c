#include "n64/text/styledtext.h"

#include <stdarg.h>

#define STYLED_TEXT_MIN(a, b) ((a) > (b) ? (b) : (a))
#define STYLED_TEXT_MAX(a, b) ((a) > (b) ? (a) : (b))

/* SN64 hoists reads through a const pointer above stores to font state. */
#define STYLED_TEXT_BYTE(pointer) (*(char *)(pointer))

/* Original arguments advance in words, including doubles at unaligned word boundaries. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
#define STYLED_TEXT_ARG(arguments, type)                                                           \
    ((arguments) =                                                                                 \
         (char *)(arguments) + ((sizeof(type) + sizeof(int) - 1) / sizeof(int)) * sizeof(int),     \
     *(type *)((char *)(arguments) - sizeof(type)))
#else
#define STYLED_TEXT_ARG(arguments, type) va_arg(arguments, type)
#endif

s32 RenderFormattedStyledText(Gfx **displayList, const char *format, ...) {
    va_list arguments;
    u16 text[STYLED_TEXT_BUFFER_LENGTH];
    s32 initialX;
    s32 value;
    s32 number;
    s32 twoDigitNumber;
    s32 negative;
    u32 count;
    u32 index;
    u16 *digits;
    u16 *hexDigits;
    u32 primaryColor;
    s32 digit;
    s32 hexDigit;
    u32 color;
    u8 *bytes;

    va_start(arguments, format);
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
    arguments = (char *)(&format + 1);
#endif
    g_wPreparedFontGlyphCount = 0;
    initialX = g_nFontCursorX;
    while (STYLED_TEXT_BYTE(format)) {
        switch (STYLED_TEXT_BYTE(format)) {
        case 'r':
            RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
            g_nFontRegionX = g_nFontCursorX = (u16)STYLED_TEXT_ARG(arguments, int);
            g_nFontRegionY = g_nFontCursorY = (u16)STYLED_TEXT_ARG(arguments, int);
            g_nFontRegionWidth = STYLED_TEXT_ARG(arguments, int);
            g_nFontRegionHeight = STYLED_TEXT_ARG(arguments, int);
            break;
        case 'x':
            RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
            g_nFontCursorX = STYLED_TEXT_ARG(arguments, int);
            break;
        case 'y':
            RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
            g_nFontCursorY = STYLED_TEXT_ARG(arguments, int);
            break;
        case 'm':
            RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
            g_bFontLayoutFlags = STYLED_TEXT_ARG(arguments, int);
            break;
        case 't':
            g_nFontFamily = (u8)STYLED_TEXT_ARG(arguments, int);
            g_pCachedFontCharacterRange = 0;
            g_pCachedFontFaceStrike = 0;
            break;
        case 'z':
            value = STYLED_TEXT_ARG(arguments, int);
            if (g_nFontDropShadowEnabled && value != g_nFontPixelHeight) {
                RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
                FlushFontGlyphBatch(displayList);
            }
            g_nFontPixelHeight = (u8)value;
            g_nFontCharacterSpacing = FONT_DEFAULT_CHARACTER_SPACING;
            g_nFontLineSpacing = (u8)value + ((u8)value >> 1);
            g_nFontShadowOffset = STYLED_TEXT_MAX(
                STYLED_TEXT_MIN((u8)value / FONT_SHADOW_HEIGHT_DIVISOR, FONT_MAX_SHADOW_OFFSET),
                FONT_MIN_SHADOW_OFFSET);
            g_pCachedFontCharacterRange = 0;
            g_pCachedFontFaceStrike = 0;
            break;
        case 'p':
            g_nFontCharacterSpacing = (s8)STYLED_TEXT_ARG(arguments, int);
            break;
        case 'h':
            g_nFontLineSpacing = (u8)STYLED_TEXT_ARG(arguments, int);
            break;
        case 'c':
            if (g_dwFontSecondaryColor != STYLED_TEXT_SECONDARY_DISABLED) {
                RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
                FlushFontGlyphBatch(displayList);
            }
            primaryColor = STYLED_TEXT_ARG(arguments, u32) | FONT_OPAQUE_ALPHA;
            g_dwFontSecondaryColor = STYLED_TEXT_SECONDARY_DISABLED;
            g_dwFontPrimaryColor = primaryColor;
            break;
        case 'C':
            value = STYLED_TEXT_ARG(arguments, u32);
            g_dwFontPrimaryColor =
                (g_dwFontPrimaryColor & FONT_OPAQUE_ALPHA) | (value & STYLED_TEXT_RGB_MASK);
            break;
        case 'g':
            RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
            FlushFontGlyphBatch(displayList);
            g_dwFontSecondaryColor = STYLED_TEXT_ARG(arguments, u32);
            break;
        case 'l':
            g_dwFontPrimaryColor = (g_dwFontPrimaryColor & STYLED_TEXT_RGB_MASK) |
                                   (STYLED_TEXT_ARG(arguments, u32) << 24);
            break;
        case '\\':
            g_nFontDropShadowEnabled = 0;
            break;
        case '/':
            g_nFontDropShadowEnabled = 1;
            break;
        case 's':
            AppendWideTextToLayout(
                displayList, g_adPreparedFontGlyphs, STYLED_TEXT_ARG(arguments, const u16 *));
            break;
        case 'a':
            bytes = STYLED_TEXT_ARG(arguments, u8 *);
            for (value = 0; bytes[value]; value++) {
                text[value] = bytes[value];
            }
            text[value] = 0;
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case 'b':
            text[0] = STYLED_TEXT_ARG(arguments, int);
            text[1] = 0;
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case 'd':
            number = STYLED_TEXT_ARG(arguments, int);
            count = 0;
            digits = text;
            if (number < 0) {
                number = -number;
                negative = 1;
            } else {
                negative = 0;
            }
            do {
                digit = number % 10;
                number /= 10;
                digits[count++] = digit + '0';
            } while (number != 0);
            if (negative) {
                digits[count++] = '-';
            }
            digits[count] = 0;
            for (index = 0; index < count / 2; index++) {
                digit = digits[index];
                digits[index] = digits[count - index - 1];
                digits[count - index - 1] = digit;
            }
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case 'i':
            twoDigitNumber = STYLED_TEXT_ARG(arguments, int);
            text[2] = 0;
            text[0] = twoDigitNumber / 10 + '0';
            text[1] = twoDigitNumber % 10 + '0';
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case '#':
        case '$':
            color = STYLED_TEXT_ARG(arguments, u32);
            count = 0;
            text[0] = '$';
            hexDigits = text + 1;
            do {
                hexDigits[count++] = g_abUppercaseHexDigits[color & 15];
                color >>= 4;
            } while (color);
            hexDigits[count] = 0;
            for (index = 0; index < count / 2; index++) {
                hexDigit = hexDigits[index];
                hexDigits[index] = hexDigits[count - index - 1];
                hexDigits[count - index - 1] = hexDigit;
            }
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case 'f':
            FormatWideDecimalTwoPlaces(text, STYLED_TEXT_ARG(arguments, double));
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case '\n':
            text[0] = '\n';
            text[1] = 0;
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        }
        format++;
        if (g_wPreparedFontGlyphCount >= STYLED_TEXT_FLUSH_THRESHOLD) {
            RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
        }
    }
    RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
    va_end(arguments);
    return g_nFontCursorX - initialX;
}
