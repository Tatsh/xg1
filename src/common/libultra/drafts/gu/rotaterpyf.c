#include "common/libultra/include/gu.h"
#include "common/libultra/include/math.h"

void guRotateRPYF(f32 matrix[4][4], f32 roll, f32 pitch, f32 yaw) {
    f32 sinRoll, cosRoll;
    f32 sinPitch, cosPitch;
    f32 sinYaw, cosYaw;
    f32 rollPitch, yawPitch;
    f32 radiansPerDegree;

    radiansPerDegree = g_flGuRotateRPYRadiansPerDegreeConstant;
    roll *= radiansPerDegree;
    pitch *= radiansPerDegree;
    yaw *= radiansPerDegree;
    g_flGuRotateRPYRadiansPerDegree = radiansPerDegree;
    sinRoll = sinf(roll);
    cosRoll = cosf(roll);
    sinPitch = sinf(pitch);
    cosPitch = cosf(pitch);
    sinYaw = sinf(yaw);
    cosYaw = cosf(yaw);
    guMtxIdentF(matrix);

    matrix[0][0] = cosPitch * cosYaw;
    matrix[0][1] = cosPitch * sinYaw;
    matrix[0][2] = -sinPitch;
    rollPitch = sinRoll * sinPitch;
    matrix[1][0] = rollPitch * cosYaw - cosRoll * sinYaw;
    matrix[1][1] = rollPitch * sinYaw + cosRoll * cosYaw;
    matrix[1][2] = sinRoll * cosPitch;
    yawPitch = cosRoll * sinPitch;
    matrix[2][0] = yawPitch * cosYaw + sinRoll * sinYaw;
    matrix[2][1] = yawPitch * sinYaw - sinRoll * cosYaw;
    matrix[2][2] = cosRoll * cosPitch;
}
