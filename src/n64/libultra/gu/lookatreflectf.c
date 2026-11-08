#include "n64/libultra/include/gu.h"

#define FTOFRAC8(value) ((s32)(((value) * 128.0) < 127.0 ? ((value) * 128.0) : 127.0) & 0xff)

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
                      f32 upZ) {
    f32 length, lookX, lookY, lookZ, rightX, rightY, rightZ;

    guMtxIdentF(matrix);
    lookX = targetX - eyeX;
    lookY = targetY - eyeY;
    lookZ = targetZ - eyeZ;
    length = -1.0 / sqrtf(lookX * lookX + lookY * lookY + lookZ * lookZ);
    lookX *= length;
    lookY *= length;
    lookZ *= length;

    rightX = upY * lookZ - upZ * lookY;
    rightY = upZ * lookX - upX * lookZ;
    rightZ = upX * lookY - upY * lookX;
    length = 1.0 / sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
    rightX *= length;
    rightY *= length;
    rightZ *= length;

    upX = lookY * rightZ - lookZ * rightY;
    upY = lookZ * rightX - lookX * rightZ;
    upZ = lookX * rightY - lookY * rightX;
    length = 1.0 / sqrtf(upX * upX + upY * upY + upZ * upZ);
    upX *= length;
    upY *= length;
    upZ *= length;

    reflection->l[0].l.dir[0] = FTOFRAC8(rightX);
    reflection->l[0].l.dir[1] = FTOFRAC8(rightY);
    reflection->l[0].l.dir[2] = FTOFRAC8(rightZ);
    reflection->l[1].l.dir[0] = FTOFRAC8(upX);
    reflection->l[1].l.dir[1] = FTOFRAC8(upY);
    reflection->l[1].l.dir[2] = FTOFRAC8(upZ);

    reflection->l[0].l.col[0] = 0;
    reflection->l[0].l.col[1] = 0;
    reflection->l[0].l.col[2] = 0;
    reflection->l[0].l.colorPadding = 0;
    reflection->l[0].l.colc[0] = 0;
    reflection->l[0].l.colc[1] = 0;
    reflection->l[0].l.colc[2] = 0;
    reflection->l[0].l.colorCopyPadding = 0;
    reflection->l[1].l.col[0] = 0;
    reflection->l[1].l.col[1] = 0x80;
    reflection->l[1].l.col[2] = 0;
    reflection->l[1].l.colorPadding = 0;
    reflection->l[1].l.colc[0] = 0;
    reflection->l[1].l.colc[1] = 0x80;
    reflection->l[1].l.colc[2] = 0;
    reflection->l[1].l.colorCopyPadding = 0;

    matrix[0][0] = rightX;
    matrix[1][0] = rightY;
    matrix[2][0] = rightZ;
    matrix[3][0] = -(eyeX * rightX + eyeY * rightY + eyeZ * rightZ);
    matrix[0][1] = upX;
    matrix[1][1] = upY;
    matrix[2][1] = upZ;
    matrix[3][1] = -(eyeX * upX + eyeY * upY + eyeZ * upZ);
    matrix[0][2] = lookX;
    matrix[1][2] = lookY;
    matrix[2][2] = lookZ;
    matrix[3][2] = -(eyeX * lookX + eyeY * lookY + eyeZ * lookZ);
    matrix[0][3] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][3] = 0.0f;
    matrix[3][3] = 1.0f;
}
