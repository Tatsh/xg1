#include "common/vector.h"

void CalculateCrossProduct3(
    f64 ax, f64 ay, f64 az, f64 bx, f64 by, f64 bz, f64 *outX, f64 *outY, f64 *outZ) {
    *outX = ay * bz - az * by;
    *outY = az * bx - ax * bz;
    *outZ = ax * by - ay * bx;
}
