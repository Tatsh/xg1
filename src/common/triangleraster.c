#include "common/triangleraster.h"

#define TRIANGLE_CENTER_EXTENT_SCALE 0.5f

enum {
    TRIANGLE_VERTEX_COUNT = 3,
    TRIANGLE_SCAN_ROWS = 32,
    TRIANGLE_LEFT_SENTINEL = 32767,
    TRIANGLE_RIGHT_SENTINEL = -1,
    TRIANGLE_COLOR_PHASE_DIVISOR = 2
};

void RasterizeAnimatedTriangleToTexture(
    u8 *pixels, s32 width, s32 height, AnimatedTriangleState *triangle, f32 scale) {
    f32 vertexX[TRIANGLE_VERTEX_COUNT];
    f32 vertexY[TRIANGLE_VERTEX_COUNT];
    s16 left[TRIANGLE_SCAN_ROWS];
    s16 right[TRIANGLE_SCAN_ROWS];
    f32 scaledWidth;
    f32 scaledHeight;
    f32 centerX;
    f32 centerY;
    s32 index;
    s32 row;
    s32 column;

    scaledWidth = width * scale;
    scaledHeight = height * scale;
    centerX = width / 2 + triangle->center.position[0] * width * TRIANGLE_CENTER_EXTENT_SCALE;
    centerY = height / 2 + triangle->center.position[1] * height * TRIANGLE_CENTER_EXTENT_SCALE;
    for (index = 0; index < TRIANGLE_SCAN_ROWS; index++) {
        left[index] = TRIANGLE_LEFT_SENTINEL;
        right[index] = TRIANGLE_RIGHT_SENTINEL;
    }
    for (index = 0; index < TRIANGLE_VERTEX_COUNT; index++) {
        vertexX[index] = centerX + triangle->vertices[index].position[0] * scaledWidth;
        vertexY[index] = centerY + triangle->vertices[index].position[1] * scaledHeight;
    }
    for (index = 0; index < TRIANGLE_VERTEX_COUNT; index++) {
        s32 next;
        s32 firstY;
        s32 lastY;
        f32 firstX;
        f32 lastX;

        firstX = vertexX[index];
        firstY = vertexY[index];
        next = index + 1;
        lastY = vertexY[next % TRIANGLE_VERTEX_COUNT];
        lastX = vertexX[next % TRIANGLE_VERTEX_COUNT];
        if (lastY < firstY) {
            f32 temporaryX;
            s32 temporaryY;

            temporaryX = firstX;
            firstX = lastX;
            lastX = temporaryX;
            temporaryY = firstY;
            firstY = lastY;
            lastY = temporaryY;
        }
        if (firstY < lastY) {
            lastX = (lastX - firstX) / (lastY - firstY);
            for (; firstY < lastY; firstY++) {
                if ((u32)firstY < TRIANGLE_SCAN_ROWS) {
                    if (firstX < left[firstY]) {
                        left[firstY] = (s32)firstX;
                    }
                    if (firstX > right[firstY]) {
                        right[firstY] = (s32)firstX;
                    }
                }
                firstX += lastX;
            }
        }
    }
    for (row = 0; row < height; row++) {
        if (right[row] >= left[row]) {
            for (column = (s16)(left[row] < 0 ? 0 : left[row]);; column++) {
                s32 lastColumn;

                lastColumn = right[row];
                if (lastColumn > width - 1) {
                    lastColumn = width - 1;
                }
                if (column > lastColumn) {
                    break;
                }
                pixels[row * width + column] = triangle->colorPhase / TRIANGLE_COLOR_PHASE_DIVISOR;
            }
        }
    }
}
