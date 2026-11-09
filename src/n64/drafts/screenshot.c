#include "n64/drafts/screenshot.h"

#include "common/libultra/include/printf.h"
#include "n64/hosttransfer.h"

void ExportMaskedBlurScreenshotTga(const char *name, u16 *current, u16 *mask) {
    s32 neighbors[SCREENSHOT_NEIGHBORS] = {-1,
                                           1,
                                           -SCREENSHOT_WIDTH,
                                           SCREENSHOT_WIDTH,
                                           -SCREENSHOT_WIDTH - 1,
                                           -SCREENSHOT_WIDTH + 1,
                                           SCREENSHOT_WIDTH - 1,
                                           SCREENSHOT_WIDTH + 1};
    char filename[SCREENSHOT_FILENAME_BYTES];
    s32 row;
    s32 column;
    s32 sample;
    s32 file;
    u16 *pixelPointer;
    u16 *maskPointer;
    u8 *output;
    u16 pixel;
    u16 weight;
    u8 blue;
    u8 green;
    u8 red;
    u8 blueSum;
    u8 greenSum;
    u8 redSum;

    sprintf(filename, g_szScreenshotFilenameFormat, name, g_nScreenshotSequenceNumber);
    g_nScreenshotSequenceNumber = (u32)g_nScreenshotSequenceNumber + 1;
    file = OpenHostTransferFile(filename, SCREENSHOT_HOST_OPEN_MODE);
    WriteCartridgeMonitorStream(file, g_abScreenshotTgaHeader, SCREENSHOT_TGA_HEADER_BYTES);
    for (row = 0; row < SCREENSHOT_HEIGHT; row++) {
        pixelPointer = current + (SCREENSHOT_HEIGHT - 1 - row) * SCREENSHOT_WIDTH;
        maskPointer = mask + (SCREENSHOT_HEIGHT - 1 - row) * SCREENSHOT_WIDTH;
        output = g_abScreenshotBgrScanline;
        for (column = 0; column < SCREENSHOT_WIDTH; column++) {
            weight = *maskPointer;
            weight = SCREENSHOT_CHANNEL_MAXIMUM - (weight & SCREENSHOT_CHANNEL_MAXIMUM);
            pixel = *pixelPointer;
            blue = (pixel >> SCREENSHOT_BLUE_SHIFT) & SCREENSHOT_CHANNEL_MAXIMUM;
            green = (pixel >> SCREENSHOT_GREEN_SHIFT) & SCREENSHOT_CHANNEL_MAXIMUM;
            red = pixel >> SCREENSHOT_RED_SHIFT;
            blueSum = greenSum = redSum = 0;
            for (sample = 0; sample < SCREENSHOT_NEIGHBORS; sample++) {
                pixel = pixelPointer[neighbors[sample]];
                blueSum += (pixel >> SCREENSHOT_BLUE_SHIFT) & SCREENSHOT_CHANNEL_MAXIMUM;
                greenSum += (pixel >> SCREENSHOT_GREEN_SHIFT) & SCREENSHOT_CHANNEL_MAXIMUM;
                redSum += pixel >> SCREENSHOT_RED_SHIFT;
            }
            blue = (blue << SCREENSHOT_CHANNEL_EXPANSION) +
                   ((((blueSum >> SCREENSHOT_AVERAGE_SHIFT) - blue) * weight
                     << SCREENSHOT_CHANNEL_EXPANSION) /
                    SCREENSHOT_CHANNEL_MAXIMUM);
            green = (green << SCREENSHOT_CHANNEL_EXPANSION) +
                    ((((greenSum >> SCREENSHOT_AVERAGE_SHIFT) - green) * weight
                      << SCREENSHOT_CHANNEL_EXPANSION) /
                     SCREENSHOT_CHANNEL_MAXIMUM);
            red = (red << SCREENSHOT_CHANNEL_EXPANSION) +
                  ((((redSum >> SCREENSHOT_AVERAGE_SHIFT) - red) * weight
                    << SCREENSHOT_CHANNEL_EXPANSION) /
                   SCREENSHOT_CHANNEL_MAXIMUM);
            *output++ = blue;
            *output++ = green;
            *output++ = red;
            pixelPointer++;
            maskPointer++;
        }
        WriteCartridgeMonitorStream(file, g_abScreenshotBgrScanline, SCREENSHOT_ROW_BYTES);
    }
    CloseHostTransferFile(file);
}
