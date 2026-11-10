#include "common/bezierbuild.h"

enum { CUBIC_BEZIER_CONTROL_COUNT = 4, CUBIC_BEZIER_DEGREE = 3 };

void EvaluateCubicBezierPosition(f64 controlPoints[4][3], f64 parameter, f64 result[3]) {
    f64 values[CUBIC_BEZIER_CONTROL_COUNT];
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
    for (j = 0; j < CUBIC_BEZIER_CONTROL_COUNT; j++) {
        values[j] = controlPoints[j][1];
    }
    for (i = 0; i < CUBIC_BEZIER_DEGREE; i++) {
        for (j = 0; j < CUBIC_BEZIER_DEGREE - i; j++) {
            values[j] = (1.0 - parameter) * values[j] + parameter * values[j + 1];
        }
    }
    result[1] = values[0];
    for (j = 0; j < CUBIC_BEZIER_CONTROL_COUNT; j++) {
        values[j] = controlPoints[j][2];
    }
    for (i = 0; i < CUBIC_BEZIER_DEGREE; i++) {
        for (j = 0; j < CUBIC_BEZIER_DEGREE - i; j++) {
            values[j] = (1.0 - parameter) * values[j] + parameter * values[j + 1];
        }
    }
    result[2] = values[0];
}
