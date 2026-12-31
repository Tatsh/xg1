#include "n64/monitor/hosttransfer.h"
#include "n64/monitor/mfs.h"

enum {
    MONITOR_READ_WINDOW = 0xb1ff0000,
    MONITOR_STREAM_READ_REQUEST = 0x505,
    MONITOR_STREAM_READ_CHUNK_BYTES = 0x8000
};

u32 ReadCartridgeMonitorStream(s32 file, void *data, u32 size) {
    u32 interruptState;
    u32 total;
    u32 chunk;
    u32 received;

    interruptState = __osDisableInt_800750D0();
    total = 0;
    while (size != 0) {
        chunk = size;
        if (MONITOR_STREAM_READ_CHUNK_BYTES < size) {
            chunk = MONITOR_STREAM_READ_CHUNK_BYTES;
        }
        received = SubmitCartridgeMonitorHostRequest(MONITOR_STREAM_READ_REQUEST, file, chunk, 0);
        if (received == 0) {
            __osRestoreInt_80075108(interruptState);
            return total;
        }
        CopyPiMappedBytesToRam((volatile u8 *)MONITOR_READ_WINDOW, data, received);
        data = (u8 *)data + received;
        size -= received;
        total += received;
    }
    __osRestoreInt_80075108(interruptState);
    return total;
}
