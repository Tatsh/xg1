#include "memory.h"

u32 GetStringLength(const char *string) {
    const char *end = string;

    while (*end) {
        end++;
    }
    return end - string;
}
