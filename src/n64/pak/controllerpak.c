#include "n64/pak/controllerpak.h"

u32 CalculateControllerPakFileSize(u32 size) {
    return (size + 0x103U) & ~0xFFU;
}
