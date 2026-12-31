#include "n64/monitor/cartridgemonitor.h"
#include "n64/monitor/mfs.h"

enum {
    CARTRIDGE_TRANSFER_MARKER_REGISTER = 0xb0000010,
    CARTRIDGE_TRANSFER_RETRY_REGISTER = 0xb0000040,
    CARTRIDGE_TRANSFER_RETRY_COUNT_REGISTER = 0xb0000044,
    CARTRIDGE_TRANSFER_ECHO_REGISTER = 0xb0000050,
    CARTRIDGE_TRANSFER_SAVED_WORDS_REGISTER = 0xb0000000,
    CARTRIDGE_TRANSFER_RESTORE_WORDS_REGISTER = 0xb0000060,
    CARTRIDGE_TRANSFER_FIRST_SIGNATURE_REGISTER = 0xb1fe0000,
    CARTRIDGE_TRANSFER_SECOND_SIGNATURE_REGISTER = 0xb1ff0000,
    CARTRIDGE_TRANSFER_FIRST_SIGNATURE = 0xaaaabbbb,
    CARTRIDGE_TRANSFER_FINAL_SIGNATURE = 0xccccdddd,
    CARTRIDGE_TRANSFER_FINAL_SIGNATURE_OFFSET = 8,
    CARTRIDGE_TRANSFER_RETRY_DELAY = 1000,
    CARTRIDGE_TRANSFER_SETTLE_DELAY = 20000,
    CARTRIDGE_TRANSFER_WORD_COUNT = 8,
    CARTRIDGE_TRANSFER_REFRESH_WORD_COUNT = 0x40000
};

void InitializeCartridgeTransferHandshake(void) {
    u32 savedWords[CARTRIDGE_TRANSFER_WORD_COUNT];
    u32 index;
    u32 marker;
    volatile u32 *transfer;
    volatile u32 *restore;

    while ((marker = ReadMfsCmdReg((volatile u32 *)CARTRIDGE_TRANSFER_MARKER_REGISTER)) == 0) {
        WriteMfsCmdReg((volatile u32 *)CARTRIDGE_TRANSFER_RETRY_REGISTER, (u32)-1);
        WriteMfsCmdReg((volatile u32 *)CARTRIDGE_TRANSFER_RETRY_COUNT_REGISTER,
                       ReadMfsCmdReg((volatile u32 *)CARTRIDGE_TRANSFER_RETRY_COUNT_REGISTER) + 1);
        BusyWaitIterations(CARTRIDGE_TRANSFER_RETRY_DELAY);
    }
    WriteMfsCmdReg((volatile u32 *)CARTRIDGE_TRANSFER_ECHO_REGISTER, marker);
    WriteMfsCmdReg((volatile u32 *)CARTRIDGE_TRANSFER_FIRST_SIGNATURE_REGISTER,
                   CARTRIDGE_TRANSFER_FIRST_SIGNATURE);
    WriteMfsCmdReg((volatile u32 *)CARTRIDGE_TRANSFER_SECOND_SIGNATURE_REGISTER,
                   CARTRIDGE_TRANSFER_FIRST_SIGNATURE);

    transfer = (volatile u32 *)CARTRIDGE_TRANSFER_SAVED_WORDS_REGISTER;
    for (index = 0; index < CARTRIDGE_TRANSFER_WORD_COUNT; index++) {
        savedWords[index] = ReadMfsCmdReg(transfer + index);
    }
    for (index = 0; index < CARTRIDGE_TRANSFER_REFRESH_WORD_COUNT; index++) {
        WriteMfsCmdReg(transfer + index, ReadMfsCmdReg(transfer + index));
    }
    BusyWaitIterations(CARTRIDGE_TRANSFER_SETTLE_DELAY);

    restore = (volatile u32 *)CARTRIDGE_TRANSFER_RESTORE_WORDS_REGISTER;
    for (index = 0; index < CARTRIDGE_TRANSFER_WORD_COUNT; index++) {
        WriteMfsCmdReg(restore + index, savedWords[index]);
    }
    WriteMfsCmdReg((volatile u32 *)(CARTRIDGE_TRANSFER_FIRST_SIGNATURE_REGISTER +
                                    CARTRIDGE_TRANSFER_FINAL_SIGNATURE_OFFSET),
                   CARTRIDGE_TRANSFER_FINAL_SIGNATURE);
    WriteMfsCmdReg((volatile u32 *)(CARTRIDGE_TRANSFER_SECOND_SIGNATURE_REGISTER +
                                    CARTRIDGE_TRANSFER_FINAL_SIGNATURE_OFFSET),
                   CARTRIDGE_TRANSFER_FINAL_SIGNATURE);
}
