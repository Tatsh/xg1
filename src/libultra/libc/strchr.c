#include "memory.h"

char *FindByteInString(const char *string, s32 value) {
    u8 byte = value;

    while ((u8)*string != byte) {
        if (*string == 0) {
            return 0;
        }
        string++;
    }
    return (char *)string;
}
