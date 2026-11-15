#include "common/libultra/include/gu.h"
#include "math.h"

#define GU_POSITION_RADIANS_PER_DEGREE 0.017453292f

extern f32 g_flGuPositionFAngleConversionScratch;

void guPositionF(f32 matrix[4][4], f32 roll, f32 pitch, f32 yaw, f32 scale, f32 x, f32 y, f32 z) {
    f32 sineRoll;
    f32 sinePitch;
    f32 sineYaw;
    f32 cosineYaw;
    f32 cosinePitch;
    f32 cosineRoll;
    f32 radiansPerDegree = GU_POSITION_RADIANS_PER_DEGREE;

    roll *= radiansPerDegree;
    pitch *= radiansPerDegree;
    yaw *= radiansPerDegree;
    g_flGuPositionFAngleConversionScratch = radiansPerDegree;

    sineRoll = sinf(roll);
    cosineRoll = cosf(roll);
    sinePitch = sinf(pitch);
    cosinePitch = cosf(pitch);
    sineYaw = sinf(yaw);
    cosineYaw = cosf(yaw);

    matrix[0][0] = cosinePitch * cosineYaw * scale;
    matrix[0][1] = cosinePitch * sineYaw * scale;
    matrix[0][2] = -sinePitch * scale;
    matrix[0][3] = 0.0f;

    matrix[1][0] = (sineRoll * sinePitch * cosineYaw - cosineRoll * sineYaw) * scale;
    matrix[1][1] = (sineRoll * sinePitch * sineYaw + cosineRoll * cosineYaw) * scale;
    matrix[1][2] = sineRoll * cosinePitch * scale;
    matrix[1][3] = 0.0f;

    matrix[2][0] = (cosineRoll * sinePitch * cosineYaw + sineRoll * sineYaw) * scale;
    matrix[2][1] = (cosineRoll * sinePitch * sineYaw - sineRoll * cosineYaw) * scale;
    matrix[2][2] = cosineRoll * cosinePitch * scale;
    matrix[2][3] = 0.0f;

    matrix[3][0] = x;
    matrix[3][1] = y;
    matrix[3][2] = z;
    matrix[3][3] = 1.0f;
}
