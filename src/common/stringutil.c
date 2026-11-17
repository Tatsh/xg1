#include "stringutil.h"

u32 GetStringSizeIncludingTerminator(const u8 *string) {
    const u8 *end = string;

    while (*end++) {
    }
    return end - string;
}
