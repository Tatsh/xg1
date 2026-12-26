#include "common/bezierbuild.h"

enum { CUBIC_BEZIER_CONTROL_COUNT = 4, CUBIC_BEZIER_DEGREE = 3 };

void EvaluateCubicBezierPosition(f64 controlPoints[4][3], f64 parameter, f64 result[3]) {
    f64 values[CUBIC_BEZIER_CONTROL_COUNT];
    const u8 *component;
    s32 zLevel;
    s32 i, j;

    for (j = 0; j < CUBIC_BEZIER_CONTROL_COUNT; j++) {
        values[j] = controlPoints[j][0];
    }
    for (i = 0; i < CUBIC_BEZIER_DEGREE; i++) {
        for (j = 0; j < CUBIC_BEZIER_DEGREE - i; j++) {
            values[j] = (1.0 - parameter) * values[j] + parameter * values[j + 1];
        }
    }
    result[0] = values[0];

    component = (const u8 *)controlPoints + sizeof(f64);
    for (j = 0; j < CUBIC_BEZIER_CONTROL_COUNT; j++) {
        values[j] = *(const f64 *)(component + j * sizeof(controlPoints[0]));
    }
    for (i = 0; i < CUBIC_BEZIER_DEGREE; i++) {
        for (j = 0; j < CUBIC_BEZIER_DEGREE - i; j++) {
            values[j] = (1.0 - parameter) * values[j] + parameter * values[j + 1];
        }
    }
    result[1] = values[0];

    component = (const u8 *)controlPoints + 2 * sizeof(f64);
    for (j = 0; j < CUBIC_BEZIER_CONTROL_COUNT; j++) {
        values[j] = *(const f64 *)(component + j * sizeof(controlPoints[0]));
    }
    for (zLevel = 0; zLevel < CUBIC_BEZIER_DEGREE; zLevel++) {
        for (j = 0; j < CUBIC_BEZIER_DEGREE - zLevel; j++) {
            values[j] = (1.0 - parameter) * values[j] + parameter * values[j + 1];
        }
    }
    result[2] = values[0];
}
