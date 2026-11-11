#include "n64/proceduralheat.h"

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
    u32 firstIntensity;
    u32 secondIntensity;
    u32 firstFaded;
    u32 secondFaded;
    u8 firstOddNibble;
    u8 firstEvenNibble;
    s32 row;
    s32 column;

    for (row = 1; row < HEAT_TEXTURE_HEIGHT; row += 2) {
        for (column = 0; column < HEAT_TEXTURE_WIDTH; column += 2) {
            firstIntensity = *intensity;
            *oddColor++ = style->palette[firstIntensity];
            intensity++;
            firstFaded = firstIntensity - (firstIntensity != 0);
            *evenColor++ = style->palette[firstFaded];
            firstOddNibble = g_abProceduralHeatIntensityNibbles[firstIntensity];
            firstEvenNibble = g_abProceduralHeatIntensityNibbles[firstFaded];

            secondIntensity = *intensity;
            *oddColor++ = style->palette[secondIntensity];
            intensity++;
            secondFaded = secondIntensity - (secondIntensity != 0);
            *evenColor++ = style->palette[secondFaded];
            *oddDetail++ =
                (firstOddNibble << 4) | g_abProceduralHeatIntensityNibbles[secondIntensity];
            *evenDetail++ =
                (firstEvenNibble << 4) | g_abProceduralHeatIntensityNibbles[secondFaded];
        }
        intensity += HEAT_TEXTURE_WIDTH;
        evenColor += HEAT_TEXTURE_WIDTH;
        oddColor += HEAT_TEXTURE_WIDTH;
        evenDetail += HEAT_TEXTURE_HALF_WIDTH;
        oddDetail += HEAT_TEXTURE_HALF_WIDTH;
    }
}
