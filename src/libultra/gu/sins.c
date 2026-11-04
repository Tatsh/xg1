#include "gu.h"

s16 sins(u16 angle) {
    s16 value;

    angle >>= GU_SINE_ANGLE_SHIFT;
    if (angle & (GU_QUARTER_TURN >> GU_SINE_ANGLE_SHIFT)) {
        value = g_anSineQuarterWave[GU_SINE_TABLE_SIZE - 1 - (angle & (GU_SINE_TABLE_SIZE - 1))];
    } else {
        value = g_anSineQuarterWave[angle & (GU_SINE_TABLE_SIZE - 1)];
    }
    if (angle & ((GU_QUARTER_TURN * 2) >> GU_SINE_ANGLE_SHIFT)) {
        return -value;
    }
    return value;
}
