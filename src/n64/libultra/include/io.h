#ifndef XG1_IO_H
#define XG1_IO_H

#include "os.h"

/** PI manager startup constants recovered from its command and event setup. */
enum {
    PI_MANAGER_EVENT_MESSAGE_CAPACITY = 1,     /*!< One pending PI completion event. */
    PI_MANAGER_THREAD_ID = 0,                  /*!< Thread identifier passed to osCreateThread. */
    PI_MANAGER_THREAD_STACK_BYTES = 4096,      /*!< Allocated PI manager thread stack size. */
    PI_MANAGER_PRIORITY_UNCHANGED = -1,        /*!< No previous priority to restore. */
    PI_MANAGER_COMPLETION_MESSAGE = 0x22222222 /*!< PI completion event payload. */
};

/** Thread running the PI device manager loop.
 * @ghidraAddress USA: 0x80160bd8
 */
extern OSThread g_adPiManagerThread;

/** Four-KiB stack for the PI manager thread.
 * @ghidraAddress USA: 0x80160d88
 */
extern u8 g_abPiManagerThreadStack[PI_MANAGER_THREAD_STACK_BYTES];

/** Queue receiving PI completion events.
 * @ghidraAddress USA: 0x80161d88
 */
extern OSMesgQueue g_adPiManagerEventQueue;

/** Single message slot backing the PI manager event queue.
 * @ghidraAddress USA: 0x80161da0
 */
extern OSMesg g_pPiManagerEventMessage;

/** Start the PI manager with caller-owned command queue storage.
 * @param priority Scheduler priority for the PI manager thread.
 * @param queue Writable command queue retained by the manager.
 * @param messages Writable backing array containing count message slots.
 * @param count Number of command message slots.
 * @pre Thread, event, and PI access services are available.
 * @ghidraAddress USA: 0x80090180
 */
void osCreatePiManager(OSPri priority, OSMesgQueue *queue, OSMesg *messages, s32 count);

#define BLOCKSIZE 32
#define MAXCONTROLLERS 4
#define CONT_NO_RESPONSE_ERROR 0x8
#define PFS_BANK_SELECT_BLOCK 0x0400
#define PFS_ONE_PAGE 8
#define PFS_PRIMARY_BANK 0
#define PFS_BANK_START_PAGE 1
#define PFS_ID_BLOCK 1
#define PFS_ERR_NEW_PACK 2
#define PFS_ERR_INCONSISTENT 3
#define PFS_ERR_INVALID 5
#define PFS_READ 0
#define PFS_WRITE 1
#define PFS_INITIALIZED 1
#define PFS_DATA_FULL 7
#define PFS_EOF 1
#define PFS_PAGE_NOT_USED 3
#define PFS_INODE_SIZE_PER_PAGE 128

typedef union {
    struct {
        u8 bank;
        u8 page;
    } inode_t;
    u16 ipage;
} __OSInodeUnit;

typedef struct {
    __OSInodeUnit inode_page[PFS_INODE_SIZE_PER_PAGE];
} __OSInode;

typedef struct {
    u32 game_code;
    u16 company_code;
    __OSInodeUnit start_page;
    u8 status;
    s8 reserved; /* The Pak directory format requires this byte. */
    u16 data_sum;
    u8 ext_name[4];
    u8 game_name[16];
} __OSDir;

typedef struct {
    s32 status;
    OSMesgQueue *queue;
    s32 channel;
    u8 id[BLOCKSIZE];
    u8 label[BLOCKSIZE];
    s32 version;
    s32 dir_size;
    s32 inode_table;
    s32 minode_table;
    s32 dir_table;
    s32 inode_start_page;
    u8 banks;
    u8 activebank;
} OSPfs;

/** @ghidraAddress USA: 0x8008c6cc */
s32 __osPfsSelectBank(OSPfs *pfs);

/** @ghidraAddress USA: 0x8008c2b0 */
s32 __osCheckId(OSPfs *pfs);

/** @ghidraAddress USA: 0x8008cfe8 */
s32 __osBlockSum(OSPfs *pfs, u8 page, u16 *sum, u8 bank);

/** @ghidraAddress USA: 0x8008d0e0 */
s32 __osPfsGetNextPage(OSPfs *pfs, u8 *bank, __OSInode *inode, __OSInodeUnit *page);

/** Read or write a complete Controller Pak inode table and synchronise its mirror.
 * Select physical bank zero first when necessary, publishing activebank before selection.
 * The checksum skips inode_start_page entries in logical bank zero and one entry elsewhere.
 * Writes update the table checksum, then write each primary block followed by its mirror.
 * A primary-write error is overwritten by the corresponding mirror-write result.
 * Reads stop on primary transfer errors. A valid primary table is copied to the mirror.
 * On checksum mismatch, read the complete mirror and compare its stored checksum with
 * the sum previously calculated from the primary table, without recalculating the sum.
 * If equal, copy the mirror to the primary. Mirror-read and repair-write errors are ignored.
 * @param pfs Writable initialised SDK handle with a valid queue, channel, and table offsets.
 * @param inode Writable complete 256-byte table, separate from pfs and internal I/O scratch.
 * @param flag PFS_WRITE writes; other values read. Only PFS_READ checks and repairs checksums.
 * @param bank Logical inode bank; zero uses inode_start_page, others skip one entry.
 * @return Zero on success, a bank-selection or checked-transfer error, or
 * PFS_ERR_INCONSISTENT when the mirror checksum differs from the primary-derived sum.
 * @pre The checksum start offset is in zero through PFS_INODE_SIZE_PER_PAGE and all
 * computed device block addresses fit sixteen bits. Caller serialises Pak access.
 * Failed mirror reads preserve readable bytes for the subsequent checksum-byte comparison.
 * @ghidraAddress USA: 0x8008c3ac
 */
s32 __osPfsRWInode(OSPfs *pfs, __OSInode *inode, u8 flag, u8 bank);

/**
 * Read one Controller Pak block while holding the shared SI access token.
 * Write one packed request, then perform up to four read DMA attempts. Each response is
 * copied locally before its error and CRC are checked. A channel error returns PFS_ERR_NOPACK.
 * A data-CRC mismatch queries Pak status; a nonzero status returns immediately, while zero
 * status retries with PFS_ERR_CONTRFAIL. Retries do not repack or resend the command.
 * Copy exactly BLOCKSIZE bytes to buffer only after a valid response. DMA submission and
 * completion-message errors are ignored. SI access is released on every returning path.
 * @param queue Initialised SI completion queue with eventual DMA notifications.
 * @param channel Controller port index, zero through three.
 * @param address Sixteen-bit Pak block address forwarded to the command packer.
 * @param buffer Writable BLOCKSIZE-byte destination; preserved unless a response validates.
 * @return Zero on success, PFS_ERR_NOPACK on a channel error, a status-query error, or
 * PFS_ERR_CONTRFAIL after four data-CRC failures with successful status queries.
 * @pre Shared PIF state and SI services are initialised. Queue and destination are accessible.
 * @ghidraAddress USA: 0x8008c740
 */
s32 __osContRamRead(OSMesgQueue *queue, s32 channel, u16 address, u8 *buffer);

/** @ghidraAddress USA: 0x8008b418 */
s32 __osClearPage(OSPfs *pfs, s32 page, u8 *buffer, u8 bank);

/** Find a Controller Pak directory entry by company, game, and optional names.
 * Only a changed Pak identity aborts the initial identity check. Directory reads are
 * propagated immediately. A null game or extension name skips that comparison; nonnull
 * names compare every byte of the corresponding fixed-width directory field.
 * @param pfs Initialised Controller Pak handle with a valid directory range.
 * @param companyCode Required company code.
 * @param gameCode Required game code.
 * @param gameName Optional sixteen-byte game name, or null to ignore it.
 * @param extensionName Optional four-byte extension name, or null to ignore it.
 * @param fileNumber Writable directory slot; receives -1 when no entry matches.
 * @return Zero on a match, PFS_ERR_INVALID when absent, PFS_ERR_NEW_PACK for changed media,
 * or the first directory-read error.
 * @pre Nonnull output, readable optional names, and initialised SI services.
 * @ghidraAddress USA: 0x8008d8d0
 */
s32 osPfsFindFile(
    OSPfs *pfs, u16 companyCode, u32 gameCode, u8 *gameName, u8 *extensionName, s32 *fileNumber);

/** Count unused Controller Pak pages across every inode bank.
 * Skip reserved pages in bank zero and the first inode entry in later banks.
 * @param pfs Initialised Controller Pak handle with readable inode banks.
 * @param bytes Writable byte count, updated only after all banks are read.
 * @return Zero on success, PFS_ERR_INVALID for an uninitialised handle,
 * PFS_ERR_NEW_PACK for changed media, or the first inode-read error.
 * @pre The inode bank count and first usable page are valid.
 * @ghidraAddress USA: 0x8008de00
 */
s32 osPfsFreeBlocks(OSPfs *pfs, s32 *bytes);

/** @ghidraAddress USA: 0x8008e0a0 */
s32 osPfsReSizeFile(
    OSPfs *pfs, u16 companyCode, u32 gameCode, u8 *gameName, u8 *extensionName, s32 byteCount);

/**
 * Write one Controller Pak block with exclusive access through the shared SI token.
 * Silently accept writes to protected blocks one through six without sending a command unless
 * force equals PFS_ID_WRITE_FORCE. Block zero and blocks at or above PFS_LABEL_AREA are writable.
 * Pack and send one write request, then read up to four responses without resending the request.
 * Copy each response locally before checking channel errors and comparing its CRC with the
 * current caller buffer. A channel error returns PFS_ERR_NOPACK. A CRC mismatch queries Pak
 * status; nonzero status returns immediately, while zero status retries with PFS_ERR_CONTRFAIL.
 * Ignore DMA submission and completion-message errors. Release SI access on every acquired path.
 * @param queue Initialised SI completion queue with eventual DMA notifications.
 * @param channel Controller port index, zero through three.
 * @param address Sixteen-bit Pak block address forwarded unchanged to the command packer.
 * @param buffer Readable BLOCKSIZE-byte payload, sampled by the packer and each CRC check.
 * @param force Only PFS_ID_WRITE_FORCE permits writes to protected identity blocks.
 * @return Zero for a valid response or a protected-block no-op, PFS_ERR_NOPACK for a channel
 * error, a nonzero status-query result, or PFS_ERR_CONTRFAIL after four CRC failures.
 * @pre Shared PIF state and SI services are initialised. Queue and payload remain accessible
 * throughout an active request. Protected-block no-ops do not access queue, buffer, or SI state.
 * @ghidraAddress USA: 0x8008b4e0
 */
s32 __osContRamWrite(OSMesgQueue *queue, s32 channel, u16 address, u8 *buffer, s32 force);

/**
 * Build the shared PIF packet for a Controller Pak block write.
 * Clear all sixteen packet words, set command execution, and insert channel skip bytes followed
 * by a write command with transmit count 35, receive count one, address CRC, and the payload.
 * Finish the forty-byte command record with a PIF terminator; natural record padding is copied.
 * @param channel Controller port index, zero through three.
 * @param address Sixteen-bit block address shifted five bits and combined with its address CRC.
 * @param buffer Readable BLOCKSIZE-byte source copied into the command record.
 * @pre Caller has exclusive SI access. Shared PIF packet is writable and disjoint from buffer.
 * @ghidraAddress USA: 0x8008b6e4
 */
void __osPackRamWriteData(s32 channel, u16 address, u8 *buffer);

/* Address CRC uses x^5 + x^4 + x^2 + 1. */
enum { CONT_ADDRESS_BITS = 11, CONT_ADDRESS_CRC_BITS = 5, CONT_ADDRESS_CRC_POLYNOMIAL = 0x15 };

/** @ghidraAddress USA: 0x8008b860 */
u8 __osContAddressCrc(u16 address);

/* Data CRC uses x^8 + x^7 + x^2 + 1. */
enum { CONT_DATA_CRC_BITS = 8, CONT_DATA_CRC_POLYNOMIAL = 0x85, CONT_DATA_CRC_HIGH_BIT = 0x80 };

/** @ghidraAddress USA: 0x8008b910 */
u8 __osContDataCrc(u8 *data);

/** @ghidraAddress USA: 0x8008a630 */
s32 osContStartReadData(OSMesgQueue *queue);

/** @ghidraAddress USA: 0x8008a410 */
s32 osContStartQuery(OSMesgQueue *queue);

typedef struct {
    u32 ramarray[15];
    u32 pifstatus;
} OSPifRam;

typedef union {
    OSPifRam packet;
    u32 words[sizeof(OSPifRam) / sizeof(u32)];
} ControllerPifRamBuffer;

typedef struct {
    u8 nop;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u16 button;
    s8 stickX;
    s8 stickY;
} __OSContReadFormat;

/** Forty-byte SDK Pak read/write response, including natural two-byte structure alignment. */
typedef struct {
    u8 dummy;           /*!< Protocol NOP preceding the transmit/receive lengths. */
    u8 txsize;          /*!< Transmitted byte count, three for a block read. */
    u8 rxsize;          /*!< Received byte count with channel errors in its top two bits. */
    u8 cmd;             /*!< Accessory-memory read or write command. */
    u16 address;        /*!< Block address shifted five bits, with its five-bit address CRC. */
    u8 data[BLOCKSIZE]; /*!< Thirty-two bytes read from or written to the Pak. */
    u8 datacrc;         /*!< Data CRC returned after the block; natural alignment follows. */
} __OSContRamReadFormat;

typedef struct {
    u8 nop;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeLow;
    u8 typeHigh;
    u8 status;
    u8 trailingNop;
} __OSContRequesFormat;

typedef struct {
    u16 button;
    s8 stickX;
    s8 stickY;
    u8 error;
} OSContPad;

#define CONT_A 0x8000
#define CONT_B 0x4000
#define CONT_G 0x2000
#define CONT_START 0x1000
#define CONT_UP 0x0800
#define CONT_DOWN 0x0400
#define CONT_LEFT 0x0200
#define CONT_RIGHT 0x0100
#define CONT_L 0x0020
#define CONT_R 0x0010
#define CONT_E 0x0008
#define CONT_D 0x0004
#define CONT_C 0x0002
#define CONT_F 0x0001

#define CHNL_ERR_MASK 0xC0
#define CHNL_ERR(format) (((format).rxsize & CHNL_ERR_MASK) >> 4)

/** @ghidraAddress USA: 0x8008a6f4 */
void osContGetReadData(OSContPad *pads);

/** @ghidraAddress USA: 0x80160909 */
extern u8 g_bControllerChannelCount;

#define CONT_CMD_REQUEST_STATUS 0
#define CONT_CMD_REQUEST_STATUS_TX 1
#define CONT_CMD_REQUEST_STATUS_RX 3
#define CONT_CMD_READ_BUTTON 1
#define CONT_CMD_READ_BUTTON_TX 1
#define CONT_CMD_READ_BUTTON_RX 4
/** Controller accessory-memory read command. */
#define CONT_CMD_READ_MEMPACK 2
/** Accessory block read transmits command and two address bytes. */
#define CONT_CMD_READ_MEMPACK_TX 3
/** Accessory block read receives 32 data bytes and one CRC byte. */
#define CONT_CMD_READ_MEMPACK_RX (BLOCKSIZE + 1)
/** PIF command for writing one accessory-memory block. */
#define CONT_CMD_WRITE_MEMPACK 3
/** Transmit size for a Controller Pak write: command, address, and one block. */
#define CONT_CMD_WRITE_MEMPACK_TX (BLOCKSIZE + 3)
/** Receive size for a Controller Pak write: one data CRC byte. */
#define CONT_CMD_WRITE_MEMPACK_RX 1
#define CONT_CMD_NOP 0xFF
#define CONT_CMD_END 0xFE
#define CONT_CMD_EXE 1
#define CONT_BUTTON_RESPONSE_FILL 0xFFFF
#define CONT_STICK_RESPONSE_FILL (-1)

/** @ghidraAddress USA: 0x801608c8 */
extern ControllerPifRamBuffer g_adOsControllerPifRam;

/** @ghidraAddress USA: 0x80160958 */
extern ControllerPifRamBuffer g_adOsPfsPifRam;

/** @ghidraAddress USA: 0x80160908 */
extern u8 g_bOsControllerLastCommand;

/**
 * Pack one accessory block read into the shared PIF buffer with preceding channel skip bytes.
 * Clear all sixteen words, set execution status, initialise response bytes to CONT_CMD_NOP,
 * encode the shifted block address with its address CRC, and append the packet terminator.
 * @param channel Controller port index, zero through three.
 * @param address Sixteen-bit Pak block address before its five-bit shift and CRC insertion.
 * @pre Caller owns SI access and shared PIF storage is writable.
 * @ghidraAddress USA: 0x8008c95c
 */
void __osPackRamReadData(s32 channel, u16 address);

/** @ghidraAddress USA: 0x8008ab58 */
void __osPackRequestData(u8 command);

/** @ghidraAddress USA: 0x8008dc30 */
void __osPfsRequestData(u8 command);

/** @ghidraAddress USA: 0x8008a79c */
void __osPackReadData(void);

/** @ghidraAddress USA: 0x8008a4c0 */
s32 __osSiRawStartDma(s32 direction, void *dramAddress);

#define SR_IE 0x00000001U
#define SR_IBIT3 0x00000400U

typedef struct {
    u16 type;
    u8 status;
    u8 error;
} OSContStatus;

/**
 * Initialise controller status and shared SI/EEPROM queues once per runtime.
 * A nonzero initialisation latch returns zero without reading arguments or updating outputs.
 * Otherwise set the latch before reading time. When elapsed cycles are below the half-second
 * power-up threshold, create a local one-message queue, recompute the clock-derived threshold,
 * and wait for a one-shot timer covering the unsigned difference. Query four controller ports
 * with one PIF write and read, blocking for completion after each DMA even when starting it fails.
 * Decode controller presence and status, reset the last command to status-query, create SI
 * access, and initialise the single-message EEPROM timer queue. Errors do not clear the latch.
 * @param queue Valid SI completion queue, unused when initialisation has already begun.
 * @param presentMask Writable controller-presence byte for the first initialisation.
 * @param status Writable array for the four controller status records on first initialisation.
 * @return Zero for an existing latch; otherwise the read DMA start result. Write DMA, timer,
 * and message receive results are ignored. Controller response errors appear in status records.
 * @pre On first initialisation, timers and SI events are configured and completion messages
 * eventually arrive. Shared controller PIF storage and output pointers satisfy their helpers'
 * bounds. Initialisation runs without competing SI operations or concurrent initialisers.
 * Clock multiplication and subtraction use unsigned 64-bit wrap; the rate is reread for the timer.
 * @ghidraAddress USA: 0x8008a890
 */
s32 osContInit(OSMesgQueue *queue, u8 *presentMask, OSContStatus *status);

/** @ghidraAddress USA: 0x8008aa88 */
void __osContGetInitData(u8 *presentMask, OSContStatus *status);

/** @ghidraAddress USA: 0x8008dd2c */
void __osPfsGetInitData(u8 *presentMask, OSContStatus *status);

/** @ghidraAddress USA: 0x8008a494 */
void osContGetQuery(OSContStatus *status);

/** @ghidraAddress USA: 0x8008b9e0 */
u16 __osSumcalc(const u8 *data, s32 length);

enum { PFS_ID_CHECKSUM_DATA_BYTES = 28 };

/** @ghidraAddress USA: 0x8008ba3c */
s32 __osIdCheckSum(u16 *data, u16 *sum, u16 *inverseSum);

#define SP_STATUS_REG (*(volatile u32 *)0xA4040010)
#define SP_MEM_ADDR_REG (*(volatile u32 *)0xA4040000)
#define SP_DRAM_ADDR_REG (*(volatile u32 *)0xA4040004)
#define SP_RD_LEN_REG (*(volatile u32 *)0xA4040008)
#define SP_WR_LEN_REG (*(volatile u32 *)0xA404000C)

/** @ghidraAddress USA: 0x800894e0 */
s32 __osSpRawStartDma(s32 direction, u32 spAddress, void *dramAddress, u32 size);

#define SI_STATUS_REG (*(volatile u32 *)0xA4800018)
#define SI_DRAM_ADDR_REG (*(volatile u32 *)0xA4800000)
#define SI_PIF_ADDR_RD64B_REG (*(volatile u32 *)0xA4800004)
#define SI_PIF_ADDR_WR64B_REG (*(volatile u32 *)0xA4800010)
#define PIF_RAM_START 0x1FC007C0U
#define AI_STATUS_REG (*(volatile u32 *)0xA450000C)
#define AI_DRAM_ADDR_REG (*(volatile u32 *)0xA4500000)
#define AI_LEN_REG (*(volatile u32 *)0xA4500004)
/** Uncached AI sample-rate divider register. */
#define AI_DACRATE_REG (*(volatile u32 *)0xA4500010)
/** Uncached AI bit-rate divider register. */
#define AI_BITRATE_REG (*(volatile u32 *)0xA4500014)
/** Uncached AI DMA control register. */
#define AI_CONTROL_REG (*(volatile u32 *)0xA4500008)

/** Audio-interface divider and DMA configuration limits. */
enum {
    AI_MIN_DAC_RATE = 132,    /*!< Smallest accepted sample-rate divider. */
    AI_BIT_RATE_DIVISOR = 66, /*!< DAC cycles per bit-rate divider step. */
    AI_MAX_BIT_RATE = 16,     /*!< Largest accepted bit-rate divider. */
    AI_CONTROL_DMA_ON = 1     /*!< Enable AI DMA. */
};

/** Bias used when rounding the floating sample-rate divider. */
#define AI_DAC_ROUNDING_BIAS 0.5f

/** @ghidraAddress USA: 0x8009a908 */
extern u8 g_bAiDmaAddressAdjustmentPending;

/** Read a word from a PI device after polling until DMA and I/O are idle.
 * @param handle Valid PI handle supplying the physical device base address.
 * @param deviceAddress Word-aligned address combined with the handle base and uncached segment.
 * @param data Writable destination for the device word.
 * @return Zero after the read. Polling has no timeout.
 * @ghidraAddress USA: 0x80091620
 */
s32 osEPiRawReadIo(OSPiHandle *handle, u32 deviceAddress, u32 *data);
/** Write a word to a PI device after polling until DMA and I/O are idle.
 * @param handle Valid PI handle supplying the physical device base address.
 * @param deviceAddress Word-aligned address combined with the handle base and uncached segment.
 * @param data Word written to the device register.
 * @return Zero after the write. Polling has no timeout.
 * @ghidraAddress USA: 0x80091670
 */
s32 osEPiRawWriteIo(OSPiHandle *handle, u32 deviceAddress, u32 data);

#define PI_STATUS_REG (*(volatile u32 *)0xA4600010)
#define PI_DRAM_ADDR_REG (*(volatile u32 *)0xA4600000)
#define PI_CART_ADDR_REG (*(volatile u32 *)0xA4600004)
#define PI_RD_LEN_REG (*(volatile u32 *)0xA4600008)
#define PI_WR_LEN_REG (*(volatile u32 *)0xA460000C)
#define PI_STATUS_DMA_BUSY 0x01
#define PI_STATUS_IO_BUSY 0x02
#define DEVICE_TYPE_CART 0
#define DEVICE_TYPE_64DD 2
#define PI_DOMAIN1 0
#define PI_DOMAIN2 1
#define PI_DOM1_ADDR2 0x10000000U
#define PI_DOM2_ADDR1 0x05000000U
#define PI_BSD_DOM2_LAT_REG (*(volatile u32 *)0xA4600024)
#define PI_BSD_DOM2_PWD_REG (*(volatile u32 *)0xA4600028)
#define PI_BSD_DOM2_PGS_REG (*(volatile u32 *)0xA460002C)
#define PI_BSD_DOM2_RLS_REG (*(volatile u32 *)0xA4600030)

enum { LEO_PI_LATENCY = 3, LEO_PI_PULSE = 6, LEO_PI_PAGE_SIZE = 6, LEO_PI_RELEASE = 2 };

/** @ghidraAddress USA: 0x80161e28 */
extern OSPiHandle g_piDiskDriveHandle;

/** @ghidraAddress USA: 0x80161e9c */
extern OSPiHandle *g_pDiskInterruptHandle;

/** @ghidraAddress USA: 0x80090710 */
OSPiHandle *osLeoDiskInit(void);

#define PI_ROM_LATENCY_MASK 0xFFU
#define PI_ROM_PULSE_SHIFT 8
#define PI_ROM_PULSE_MASK 0xFFU
#define PI_ROM_PAGE_SIZE_SHIFT 16
#define PI_ROM_PAGE_SIZE_MASK 0xFU
#define PI_ROM_RELEASE_SHIFT 20
#define PI_ROM_RELEASE_MASK 0xFU

/** @ghidraAddress USA: 0x80090620 */
OSPiHandle *osCartRomInit(void);

#define SP_PC_REG (*(volatile u32 *)0xA4080000)
#define SP_SET_YIELD 0x400
#define SP_CLR_HALT 0x1
#define SP_CLR_BROKE 0x4
#define SP_CLR_SSTEP 0x20
#define SP_SET_INTR_BREAK 0x100
#define SP_STATUS_YIELD 0x80
#define SP_STATUS_YIELDED 0x100
#define K0BASE 0x80000000U
#define K1BASE 0xA0000000U
#define K2BASE 0xC0000000U
#define KDM_TO_PHYS(address) ((u32)(unsigned long)(address) & 0x1FFFFFFFU)

typedef struct {
    u32 type;
    u32 flags;
    u64 *ucode_boot;
    u32 ucode_boot_size;
    u64 *ucode;
    u32 ucode_size;
    u64 *ucode_data;
    u32 ucode_data_size;
    u64 *dram_stack;
    u32 dram_stack_size;
    u64 *output_buff;
    u64 *output_buff_size;
    u64 *data_ptr;
    u32 data_size;
    u64 *yield_data_ptr;
    u32 yield_data_size;
} OSTask_t;

typedef union {
    OSTask_t t;
    s64 force_structure_alignment;
} OSTask;

typedef u32 OSYieldResult;

#define OS_TASK_YIELDED 0x1
#define OS_TASK_DP_WAIT 0x2

/** RSP task flags, yield-buffer geometry, and instruction-memory addresses. */
enum {
    OS_TASK_LOADABLE = 4,       /*!< Yield buffer contains a replacement microcode pointer. */
    OS_YIELD_DATA_SIZE = 0xc00, /*!< Bytes reserved for a yielded task image. */
    SP_IMEM_START = 0x04001000, /*!< RSP instruction-memory base address. */
    SP_CLR_TASKDONE = 0x200,    /*!< Clear task-complete status before loading. */
    SP_CLR_YIELD = 0x800,       /*!< Clear the yield-request status bit. */
    SP_CLR_YIELDED = 0x2000     /*!< Clear the task-yielded status bit. */
};

/** Copy a task to SDK scratch and convert nonnull task pointers to physical addresses.
 * @param task Readable 64-byte source task.
 * @return Fixed scratch task at 0x8015f648, overwritten by the next conversion.
 * @ghidraAddress USA: 0x80089170
 */
OSTask *_VirtualToPhysicalTask(OSTask *task);

/** Scratch descriptor shared by RSP task conversion and loading.
 * @ghidraAddress USA: 0x8015f648
 */
extern OSTask g_spPhysicalTaskDescriptor;

/** Load the RSP task image and boot microcode into instruction memory.
 * Convert task pointers through SDK scratch. A yielded task takes its data
 * from the yield buffer; a loadable yielded task reads the replacement
 * microcode address from the last word of that buffer. Flush the scratch
 * task, clear RSP status, then retry program-counter and DMA commands while
 * the device reports busy. The final boot-code DMA may still be in flight.
 * @param task Writable source task; its yielded flag is cleared when set.
 * @pre Task pointers and yield data are valid for the selected flags. Caller
 * owns the RSP and eventually obtains an idle device for each busy loop.
 * @ghidraAddress USA: 0x8008928c
 */
void osSpTaskLoad(OSTask *task);

/** @ghidraAddress USA: 0x8008941c */
void osSpTaskStartGo(OSTask *task);

/** @ghidraAddress USA: 0x80089590 */
OSYieldResult osSpTaskYielded(OSTask *task);

/** @ghidraAddress USA: 0x80089140 */
s32 __osAiDeviceBusy(void);

/** @ghidraAddress USA: 0x800894a0 */
s32 __osSpSetPc(u32 pc);

/** @ghidraAddress USA: 0x80089460 */
s32 __osSpDeviceBusy(void);

/** @ghidraAddress USA: 0x8008a390 */
s32 __osSiDeviceBusy(void);

/** @ghidraAddress USA: 0x8008a3c0 */
s32 __osSiRawWriteIo(u32 deviceAddress, u32 value);

/** @ghidraAddress USA: 0x8008a340 */
s32 __osSiRawReadIo(u32 deviceAddress, u32 *value);

/** @ghidraAddress USA: 0x80090120 */
s32 osPiRawReadIo(u32 deviceOffset, u32 *value);

/** @ghidraAddress USA: 0x80090310 */
s32 osPiRawStartDma(s32 direction, u32 deviceAddress, void *dramAddress, u32 size);

/** @ghidraAddress USA: 0x80000308 */
extern void *g_pRomBaseAddress;

/** @ghidraAddress USA: 0x8008a604 */
void __osSiRelAccess(void);

/** @ghidraAddress USA: 0x8009b6c8 */
extern s32 g_nSiAccessQueueInitialized;

/** @ghidraAddress USA: 0x8008a570 */
void __osSiCreateAccessQueue(void);

/** @ghidraAddress USA: 0x8008a5c0 */
void __osSiGetAccess(void);

/** @ghidraAddress USA: 0x8009b808 */
extern s32 g_nPiAccessQueueInitialized;

/** @ghidraAddress USA: 0x800916c0 */
void __osPiCreateAccessQueue(void);

/** @ghidraAddress USA: 0x80091710 */
void __osPiGetAccess(void);

/** @ghidraAddress USA: 0x80091754 */
void __osPiRelAccess(void);

/** @ghidraAddress USA: 0x80089490 */
void __osSpSetStatus(u32 status);

/** @ghidraAddress USA: 0x80089610 */
u32 __osSpGetStatus(void);

/** @ghidraAddress USA: 0x80089570 */
void osSpTaskYield(void);

#endif
