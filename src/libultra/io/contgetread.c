#include "io.h"

void osContGetReadData(OSContPad *pads) {
    u8 *pointer;
    __OSContReadFormat format;
    s32 index;

    pointer = (u8 *)&g_adOsControllerPifRam;
    for (index = 0; index < g_bControllerChannelCount;
         index++, pointer += sizeof(__OSContReadFormat), pads++) {
        format = *(__OSContReadFormat *)pointer;
        pads->error = CHNL_ERR(format);
        if (pads->error == 0) {
            pads->button = format.button;
            pads->stickX = format.stickX;
            pads->stickY = format.stickY;
        }
    }
}
