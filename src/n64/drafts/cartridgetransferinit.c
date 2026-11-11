#include "n64/cartridgemonitor.h"
#include "n64/mfs.h"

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
    volatile u32 *reg;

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

    index = 0;
    reg = (volatile u32 *)CARTRIDGE_TRANSFER_SAVED_WORDS_REGISTER;
    while (index < CARTRIDGE_TRANSFER_WORD_COUNT) {
        savedWords[index] = ReadMfsCmdReg(reg);
        index++;
        reg++;
    }
    index = 0;
    reg = (volatile u32 *)CARTRIDGE_TRANSFER_SAVED_WORDS_REGISTER;
    while (index < CARTRIDGE_TRANSFER_REFRESH_WORD_COUNT) {
        WriteMfsCmdReg(reg, ReadMfsCmdReg(reg));
        index++;
        reg++;
    }
    BusyWaitIterations(CARTRIDGE_TRANSFER_SETTLE_DELAY);

    index = 0;
    reg = (volatile u32 *)CARTRIDGE_TRANSFER_RESTORE_WORDS_REGISTER;
    while (index < CARTRIDGE_TRANSFER_WORD_COUNT) {
        WriteMfsCmdReg(reg, savedWords[index]);
        reg++;
        index++;
    }
    WriteMfsCmdReg((volatile u32 *)(CARTRIDGE_TRANSFER_FIRST_SIGNATURE_REGISTER +
                                    CARTRIDGE_TRANSFER_FINAL_SIGNATURE_OFFSET),
                   CARTRIDGE_TRANSFER_FINAL_SIGNATURE);
    WriteMfsCmdReg((volatile u32 *)(CARTRIDGE_TRANSFER_SECOND_SIGNATURE_REGISTER +
                                    CARTRIDGE_TRANSFER_FINAL_SIGNATURE_OFFSET),
                   CARTRIDGE_TRANSFER_FINAL_SIGNATURE);
}
