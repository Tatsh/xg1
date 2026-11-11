#include "n64/libultra/include/motor.h"
#include "n64/libultra/include/pfsidentify.h"

enum { MOTOR_BANK_VALUE = 0x80, MOTOR_COMMAND_ADDRESS = 0x600 };

s32 osMotorInit(OSMesgQueue *queue, OSPfs *pfs, s32 channel) {
    s32 i;
    s32 result;
    u8 buffer[BLOCKSIZE];

    pfs->queue = queue;
    pfs->channel = channel;
    pfs->status = 0;
    pfs->activebank = MOTOR_BANK_VALUE;

    for (i = 0; i < BLOCKSIZE; i++) {
        buffer[i] = MOTOR_BANK_VALUE;
    }
    result = __osContRamWrite(queue, channel, PFS_BANK_SELECT_BLOCK, buffer, 0);
    if (result == PFS_ERR_NEW_PACK) {
        result = __osContRamWrite(queue, channel, PFS_BANK_SELECT_BLOCK, buffer, 0);
    }
    if (result != 0) {
        return result;
    }
    result = __osContRamRead(queue, channel, PFS_BANK_SELECT_BLOCK, buffer);
    if (result == PFS_ERR_NEW_PACK) {
        result = PFS_ERR_CONTRFAIL;
    }
    if (result != 0) {
        return result;
    }
    if (buffer[BLOCKSIZE - 1] != MOTOR_BANK_VALUE) {
        return PFS_ERR_DEVICE;
    }

    for (i = 0; i < BLOCKSIZE; i++) {
        g_abRumbleMotorOnWritePattern[i] = 1;
        g_abRumbleMotorOffWritePattern[i] = 0;
    }
    _MakeMotorData(channel,
                   MOTOR_COMMAND_ADDRESS,
                   g_abRumbleMotorOnWritePattern,
                   &g_adRumbleMotorOnPifPackets[channel]);
    _MakeMotorData(channel,
                   MOTOR_COMMAND_ADDRESS,
                   g_abRumbleMotorOffWritePattern,
                   &g_adRumbleMotorOffPifPackets[channel]);
    return 0;
}
