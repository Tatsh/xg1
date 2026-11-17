#include "styledtext.h"

#include <stdarg.h>

#define STYLED_TEXT_MIN(a, b) ((a) < (b) ? (a) : (b))
#define STYLED_TEXT_MAX(a, b) ((a) > (b) ? (a) : (b))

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
    char *formatData = (char *)format;
    va_list arguments;
    u16 text[STYLED_TEXT_BUFFER_LENGTH];
    s32 initialX;
    s32 value;
    s32 negative;
    u32 count;
    u32 index;
    u16 digit;
    u32 color;
    const u8 *bytes;

    va_start(arguments, formatData);
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
    arguments = (char *)(&formatData + 1);
#endif
    g_wPreparedFontGlyphCount = 0;
    initialX = g_nFontCursorX;
    for (; *formatData; formatData++) {
        switch (*formatData) {
        case 'r':
            RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
            g_nFontCursorX = g_nFontRegionX = (u16)STYLED_TEXT_ARG(arguments, int);
            g_nFontCursorY = g_nFontRegionY = (u16)STYLED_TEXT_ARG(arguments, int);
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
            g_dwFontSecondaryColor = STYLED_TEXT_SECONDARY_DISABLED;
            g_dwFontPrimaryColor = STYLED_TEXT_ARG(arguments, u32) | FONT_OPAQUE_ALPHA;
            break;
        case 'C':
            color = STYLED_TEXT_ARG(arguments, u32);
            g_dwFontPrimaryColor =
                (g_dwFontPrimaryColor & FONT_OPAQUE_ALPHA) | (color & STYLED_TEXT_RGB_MASK);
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
            bytes = STYLED_TEXT_ARG(arguments, const u8 *);
            count = 0;
            while (*bytes) {
                text[count++] = *bytes++;
            }
            text[count] = 0;
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case 'b':
            text[0] = STYLED_TEXT_ARG(arguments, int);
            text[1] = 0;
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case 'd':
            value = STYLED_TEXT_ARG(arguments, int);
            count = 0;
            if (value < 0) {
                value = -value;
                negative = 1;
            } else {
                negative = 0;
            }
            do {
                text[count++] = value % 10 + '0';
                value /= 10;
            } while (value);
            if (negative) {
                text[count++] = '-';
            }
            text[count] = 0;
            for (index = 0; index < count / 2; index++) {
                digit = text[index];
                text[index] = text[count - index - 1];
                text[count - index - 1] = digit;
            }
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case 'i':
            value = STYLED_TEXT_ARG(arguments, int);
            text[2] = 0;
            text[0] = value / 10 + '0';
            text[1] = value % 10 + '0';
            AppendWideTextToLayout(displayList, g_adPreparedFontGlyphs, text);
            break;
        case '#':
        case '$':
            color = STYLED_TEXT_ARG(arguments, u32);
            count = 0;
            text[0] = '$';
            do {
                text[1 + count++] = g_abUppercaseHexDigits[color & 15];
                color >>= 4;
            } while (color);
            text[count + 1] = 0;
            for (index = 0; index < count / 2; index++) {
                digit = text[1 + index];
                text[1 + index] = text[count - index];
                text[count - index] = digit;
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
        if (g_wPreparedFontGlyphCount >= STYLED_TEXT_FLUSH_THRESHOLD) {
            RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
        }
    }
    RenderPreparedTextLine(displayList, g_adPreparedFontGlyphs, 0);
    va_end(arguments);
    return g_nFontCursorX - initialX;
}
