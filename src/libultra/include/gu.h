#ifndef XG1_GU_H
#define XG1_GU_H

#include "gbi.h"

enum { GU_QUARTER_TURN = 0x4000, GU_SINE_TABLE_SIZE = 1024, GU_SINE_ANGLE_SHIFT = 4 };

enum { GU_MTX_FRACTION_BITS = 16, GU_MTX_HALF_WORDS = 8 };

#define GU_MTX_INTEGER_MASK 0xffff0000U
#define GU_MTX_FRACTION_MASK 0xffffU
#define FTOFIX32(value) ((s32)((value) * (f32)(1U << GU_MTX_FRACTION_BITS)))

/** @ghidraAddress USA: 0x80099db8 */
extern const s16 g_anSineQuarterWave[GU_SINE_TABLE_SIZE];

/** @ghidraAddress USA: 0x8007c3f0 */
void guAlignF(f32 matrix[4][4], f32 angle, f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007c5b0 */
void guAlign(u32 matrix[16], f32 angle, f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007c7b0 */
void guLookAtF(f32 matrix[4][4],
               f32 eyeX,
               f32 eyeY,
               f32 eyeZ,
               f32 targetX,
               f32 targetY,
               f32 targetZ,
               f32 upX,
               f32 upY,
               f32 upZ);

/** @ghidraAddress USA: 0x8007ca68 */
void guLookAt(u32 matrix[16],
              f32 eyeX,
              f32 eyeY,
              f32 eyeZ,
              f32 targetX,
              f32 targetY,
              f32 targetZ,
              f32 upX,
              f32 upY,
              f32 upZ);

/** @ghidraAddress USA: 0x8007cae0 */
void guLookAtReflectF(f32 matrix[4][4],
                      LookAt *reflection,
                      f32 eyeX,
                      f32 eyeY,
                      f32 eyeZ,
                      f32 targetX,
                      f32 targetY,
                      f32 targetZ,
                      f32 upX,
                      f32 upY,
                      f32 upZ);

/** @ghidraAddress USA: 0x8007cf20 */
void guLookAtReflect(Mtx *matrix,
                     LookAt *reflection,
                     f32 eyeX,
                     f32 eyeY,
                     f32 eyeZ,
                     f32 targetX,
                     f32 targetY,
                     f32 targetZ,
                     f32 upX,
                     f32 upY,
                     f32 upZ);

/** @ghidraAddress USA: 0x8007d570 */
void guOrthoF(f32 matrix[4][4],
              f32 left,
              f32 right,
              f32 bottom,
              f32 top,
              f32 nearPlane,
              f32 farPlane,
              f32 scale);

/** @ghidraAddress USA: 0x8007d6c4 */
void guOrtho(u32 matrix[16],
             f32 left,
             f32 right,
             f32 bottom,
             f32 top,
             f32 nearPlane,
             f32 farPlane,
             f32 scale);

/** @ghidraAddress USA: 0x8007e0c0 */
void guPositionF(f32 matrix[4][4], f32 roll, f32 pitch, f32 yaw, f32 scale, f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007e270 */
void guPosition(u32 matrix[16], f32 roll, f32 pitch, f32 yaw, f32 scale, f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007d730 */
void guPerspectiveF(f32 matrix[4][4],
                    u16 *normalization,
                    f32 fieldOfView,
                    f32 aspect,
                    f32 nearPlane,
                    f32 farPlane,
                    f32 scale);

/** @ghidraAddress USA: 0x8007d960 */
void guPerspective(u32 matrix[16],
                   u16 *normalization,
                   f32 fieldOfView,
                   f32 aspect,
                   f32 nearPlane,
                   f32 farPlane,
                   f32 scale);

/** @ghidraAddress USA: 0x8007d9c0 */
void guRotateF(f32 matrix[4][4], f32 angle, f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007db54 */
void guRotate(u32 matrix[16], f32 angle, f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007dbb0 */
void guRotateRPYF(f32 matrix[4][4], f32 roll, f32 pitch, f32 yaw);

/** @ghidraAddress USA: 0x8007dcfc */
void guRotateRPY(u32 matrix[16], f32 roll, f32 pitch, f32 yaw);

/** @ghidraAddress USA: 0x8007dd50 */
void guScaleF(f32 matrix[4][4], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007dda4 */
void guScale(u32 matrix[16], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007e020 */
void guTranslateF(f32 matrix[4][4], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007e068 */
void guTranslate(Mtx *matrix, f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8007dfb0 */
s16 sins(u16 angle);

/** @ghidraAddress USA: 0x8007c780 */
s16 coss(u16 angle);

/** @ghidraAddress USA: 0x8007d0a0 */
void guMtxIdentF(f32 matrix[4][4]);

/** @ghidraAddress USA: 0x8007cfa0 */
void guMtxF2L(const f32 source[4][4], u32 destination[16]);

/** @ghidraAddress USA: 0x8007d128 */
void guMtxIdent(u32 matrix[16]);

/** @ghidraAddress USA: 0x8007c600 */
f32 sqrtf(f32 value);

/** @ghidraAddress USA: 0x8007d4e0 */
void guNormalize(f32 *x, f32 *y, f32 *z);

/** @ghidraAddress USA: 0x8007d158 */
void guMtxL2F(f32 destination[4][4], const u32 source[16]);

/** @ghidraAddress USA: 0x8007d210 */
void guMtxXFMF(f32 matrix[4][4], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ);

/** @ghidraAddress USA: 0x8007d420 */
void guMtxXFML(const u32 matrix[16], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ);

/** @ghidraAddress USA: 0x8007d2b0 */
void guMtxCatF(f32 first[4][4], f32 second[4][4], f32 destination[4][4]);

/** @ghidraAddress USA: 0x8007d480 */
void guMtxCatL(const u32 first[16], const u32 second[16], u32 destination[16]);

#endif
