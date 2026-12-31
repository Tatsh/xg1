#include "n64/track/fixedscaledeuler.h"

#include "math.h"

void BuildFixedScaledEulerTransform(Mtx *matrix,
                                    f32 xDegrees,
                                    f32 yDegrees,
                                    f32 zDegrees,
                                    f32 scaleX,
                                    f32 scaleY,
                                    f32 scaleZ,
                                    f32 x,
                                    f32 y,
                                    f32 z) {
    f32 floating[4][4];
    f32 xRadians, yRadians, zRadians;
    f32 sineX, cosineX;
    f32 sineY, cosineY;
    f32 sineZ, cosineZ;

    xRadians = xDegrees * g_flFixedEulerRadiansPerDegree;
    yRadians = yDegrees * g_flFixedEulerRadiansPerDegree;
    zRadians = zDegrees * g_flFixedEulerRadiansPerDegree;
    sineX = sinf(xRadians);
    cosineX = cosf(xRadians);
    sineY = sinf(yRadians);
    cosineY = cosf(yRadians);
    sineZ = sinf(zRadians);
    cosineZ = cosf(zRadians);

    floating[0][0] = (cosineY * cosineZ) * scaleX;
    floating[0][1] = (cosineY * sineZ) * scaleX;
    floating[0][2] = -sineY * scaleX;
    floating[0][3] = 0;
    floating[1][0] = ((sineX * sineY) * cosineZ - cosineX * sineZ) * scaleY;
    floating[1][1] = ((sineX * sineY) * sineZ + cosineX * cosineZ) * scaleY;
    floating[1][2] = (sineX * cosineY) * scaleY;
    floating[1][3] = 0;
    floating[2][0] = ((cosineX * sineY) * cosineZ + sineX * sineZ) * scaleZ;
    floating[2][1] = ((cosineX * sineY) * sineZ - sineX * cosineZ) * scaleZ;
    floating[2][2] = (cosineX * cosineY) * scaleZ;
    floating[2][3] = 0;
    floating[3][0] = x;
    floating[3][1] = y;
    floating[3][2] = z;
    floating[3][3] = g_flFixedEulerHomogeneousUnit;
    guMtxF2L(floating, (u32 *)matrix);
}
