#include "io.h"
#include "pfsidentify.h"

enum { CONT_RAM_READ_INITIAL_RETRY_COUNTER = 2 };

s32 __osContRamRead(OSMesgQueue *queue, s32 channel, u16 address, u8 *buffer) {
    s32 result = 0;
    s32 i;
    u8 *pointer = (u8 *)&g_adOsPfsPifRam;
    __OSContRamReadFormat format;
    s32 retry = CONT_RAM_READ_INITIAL_RETRY_COUNTER;

    __osSiGetAccess();
    g_bOsControllerLastCommand = CONT_CMD_READ_MEMPACK;
    __osPackRamReadData(channel, address);
    result = __osSiRawStartDma(OS_WRITE, &g_adOsPfsPifRam);
    osRecvMesg(queue, 0, OS_MESG_BLOCK);
    do {
        result = __osSiRawStartDma(OS_READ, &g_adOsPfsPifRam);
        osRecvMesg(queue, 0, OS_MESG_BLOCK);
        pointer = (u8 *)&g_adOsPfsPifRam;
        if (channel != 0) {
            for (i = 0; i < channel; i++) {
                pointer++;
            }
        }
        format = *(__OSContRamReadFormat *)pointer;
        result = CHNL_ERR(format);
        if (result == 0) {
            u8 crc;

            crc = __osContDataCrc(format.data);
            if (crc != format.datacrc) {
                result = __osPfsGetStatus(queue, channel);
                if (result != 0) {
                    __osSiRelAccess();
                    return result;
                }
                result = PFS_ERR_CONTRFAIL;
            } else {
                for (i = 0; i < BLOCKSIZE; i++) {
                    *buffer++ = format.data[i];
                }
            }
        } else {
            result = PFS_ERR_NOPACK;
        }
        if (result != PFS_ERR_CONTRFAIL) {
            break;
        }
    } while (0 <= retry--);
    __osSiRelAccess();
    return result;
}

void __osPackRamReadData(s32 channel, u16 address) {
    u8 *pointer = (u8 *)g_adOsPfsPifRam.packet.ramarray;
    __OSContRamReadFormat format;
    s32 index;

    for (index = 0; index < (s32)(sizeof(g_adOsPfsPifRam) / sizeof(u32)); index++) {
        g_adOsPfsPifRam.words[index] = 0;
    }
    g_adOsPfsPifRam.packet.pifstatus = CONT_CMD_EXE;
    format.dummy = CONT_CMD_NOP;
    format.txsize = CONT_CMD_READ_MEMPACK_TX;
    format.rxsize = CONT_CMD_READ_MEMPACK_RX;
    format.cmd = CONT_CMD_READ_MEMPACK;
    format.address = (address << CONT_ADDRESS_CRC_BITS) | __osContAddressCrc(address);
    format.datacrc = CONT_CMD_NOP;
    for (index = 0; index < BLOCKSIZE; index++) {
        format.data[index] = CONT_CMD_NOP;
    }
    if (channel != 0) {
        for (index = 0; index < channel; index++) {
            *pointer++ = 0;
        }
    }
    *(__OSContRamReadFormat *)pointer = format;
    pointer += sizeof(format);
    *pointer = CONT_CMD_END;
}
