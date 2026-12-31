#include "initialize.h"
#include "io.h"
#include "n64/audio/audioinit.h"

s32 osAiSetFrequency(u32 frequency) {
    register u32 dacRate;
    register u8 bitRate;
    register f32 divisor;

    divisor = (s32)g_dwVideoClockHz / (f32)frequency + AI_DAC_ROUNDING_BIAS;
    dacRate = divisor;
    if (dacRate < AI_MIN_DAC_RATE) {
        return -1;
    }
    bitRate = dacRate / AI_BIT_RATE_DIVISOR;
    if (bitRate > AI_MAX_BIT_RATE) {
        bitRate = AI_MAX_BIT_RATE;
    }
    AI_DACRATE_REG = dacRate - 1;
    AI_BITRATE_REG = bitRate - 1;
    AI_CONTROL_REG = AI_CONTROL_DMA_ON;
    return (s32)g_dwVideoClockHz / (s32)dacRate;
}
