#ifndef XG1_TEXTUREUTIL_H
#define XG1_TEXTUREUTIL_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8004f8a8 */
extern __inline__ s32 GetTextureDimensionPowerOfTwoExponent(s32 dimension) {
    switch (dimension) {
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    case 32:
        return 5;
    case 64:
        return 6;
    case 128:
        return 7;
    case 256:
        return 8;
    default:
        return 0;
    }
}

#endif
