#include "common/scaledeuler.h"

#include "math.h"

void BuildScaledEulerTransformMatrix(f32 matrix[4][4],
                                     f32 xDegrees,
                                     f32 yDegrees,
                                     f32 zDegrees,
                                     f32 scaleX,
                                     f32 scaleY,
                                     f32 scaleZ,
                                     f32 x,
                                     f32 y,
                                     f32 z) {
    f32 sineX, cosineX;
    f32 sineY, cosineY;
    f32 sineZ, cosineZ;

    xDegrees *= g_flFixedEulerRadiansPerDegree;
    yDegrees *= g_flFixedEulerRadiansPerDegree;
    zDegrees *= g_flFixedEulerRadiansPerDegree;
    sineX = sinf(xDegrees);
    cosineX = cosf(xDegrees);
    sineY = sinf(yDegrees);
    cosineY = cosf(yDegrees);
    sineZ = sinf(zDegrees);
    cosineZ = cosf(zDegrees);

    matrix[0][0] = (cosineY * cosineZ) * scaleX;
    matrix[0][1] = (cosineY * sineZ) * scaleX;
    matrix[0][2] = -sineY * scaleX;
    matrix[0][3] = 0;
    matrix[1][0] = ((sineX * sineY) * cosineZ - cosineX * sineZ) * scaleY;
    matrix[1][1] = ((sineX * sineY) * sineZ + cosineX * cosineZ) * scaleY;
    matrix[1][2] = (sineX * cosineY) * scaleY;
    matrix[1][3] = 0;
    matrix[2][0] = ((cosineX * sineY) * cosineZ + sineX * sineZ) * scaleZ;
    matrix[2][1] = ((cosineX * sineY) * sineZ - sineX * cosineZ) * scaleZ;
    matrix[2][2] = (cosineX * cosineY) * scaleZ;
    matrix[2][3] = 0;
    matrix[3][0] = x;
    matrix[3][1] = y;
    matrix[3][2] = z;
    matrix[3][3] = g_flScaledEulerHomogeneousUnit;
}
