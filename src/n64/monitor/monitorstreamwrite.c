#include "n64/monitor/hosttransfer.h"
#include "n64/monitor/mfs.h"

enum {
    MONITOR_STREAM_WINDOW = 0xb1ff0000,
    MONITOR_STREAM_WRITE_REQUEST = 0x606,
    MONITOR_STREAM_CHUNK_BYTES = 0x8000
};

u32 WriteCartridgeMonitorStream(s32 file, const void *data, u32 size) {
    u32 interruptState;
    u32 total;
    u32 chunk;
    u32 written;

    interruptState = __osDisableInt_800750D0();
    total = 0;
    while (size != 0) {
        chunk = size;
        if (MONITOR_STREAM_CHUNK_BYTES < size) {
            chunk = MONITOR_STREAM_CHUNK_BYTES;
        }
        WriteRamBufferThroughPiWords((volatile u8 *)MONITOR_STREAM_WINDOW, data, chunk);
        written = SubmitCartridgeMonitorHostRequest(MONITOR_STREAM_WRITE_REQUEST, file, chunk, 0);
        if (written == 0) {
            __osRestoreInt_80075108(interruptState);
            return total;
        }
        data = (const u8 *)data + written;
        size -= written;
        total += written;
    }
    __osRestoreInt_80075108(interruptState);
    return total;
}
