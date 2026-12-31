#include "n64/frontend/proceduralheat.h"

enum {
    HEAT_TEXTURE_WIDTH = 32,
    HEAT_TEXTURE_HEIGHT = 48,
    HEAT_TEXTURE_HALF_WIDTH = HEAT_TEXTURE_WIDTH / 2
};

void ConvertHeatIntensityToRenderTextures(ProceduralHeatStyleView *style) {
    u16 *evenColor = style->colorTexture;
    u16 *oddColor = evenColor + HEAT_TEXTURE_WIDTH;
    u8 *intensity = style->intensity + HEAT_TEXTURE_WIDTH;
    u8 *evenDetail = style->detailTexture;
    u8 *oddDetail = evenDetail + HEAT_TEXTURE_HALF_WIDTH;
    s32 level;
    u32 faded;
    u32 firstOddNibble;
    u32 firstEvenNibble;
    u8 secondOddNibble;
    u8 secondEvenNibble;
    s32 row;
    s32 column;

    for (row = 1; row < HEAT_TEXTURE_HEIGHT; row += 2) {
        for (column = 0; column < HEAT_TEXTURE_WIDTH; column += 2) {
            level = *intensity;
            *oddColor++ = style->palette[level];
            intensity++;
            faded = level - (level != 0);
            *evenColor++ = style->palette[faded];
            firstOddNibble = g_abProceduralHeatIntensityNibbles[level];
            firstEvenNibble = g_abProceduralHeatIntensityNibbles[faded];
            level = *intensity;
            intensity++;
            *oddColor++ = style->palette[level];
            faded = level - (level != 0);
            *evenColor++ = style->palette[faded];
            secondOddNibble = g_abProceduralHeatIntensityNibbles[level];
            secondEvenNibble = g_abProceduralHeatIntensityNibbles[faded];
            *oddDetail++ = (firstOddNibble << 4) | secondOddNibble;
            *evenDetail++ = (firstEvenNibble << 4) | secondEvenNibble;
        }
        intensity += HEAT_TEXTURE_WIDTH;
        evenColor += HEAT_TEXTURE_WIDTH;
        oddColor += HEAT_TEXTURE_WIDTH;
        evenDetail += HEAT_TEXTURE_HALF_WIDTH;
        oddDetail += HEAT_TEXTURE_HALF_WIDTH;
    }
}
