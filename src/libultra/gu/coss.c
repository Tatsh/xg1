#include "gu.h"

s16 coss(u16 angle) {
    return sins(angle + GU_QUARTER_TURN);
}
