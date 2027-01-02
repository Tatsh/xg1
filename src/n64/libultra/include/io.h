#ifndef XG1_IO_H
#define XG1_IO_H

/**
 * @file
 * SDK device interface (PI manager, Controller Pak file system, controller and PIF packets, SI,
 * SP, AI, and PI registers and raw access, RSP tasks, and device access queues).
 */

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

/** Bytes in one Controller Pak block. */
#define BLOCKSIZE 32
/** Number of controller ports. */
#define MAXCONTROLLERS 4
/** Controller status error bit reporting that no controller responded. */
#define CONT_NO_RESPONSE_ERROR 0x8
/** Pak block address whose write selects the active bank. */
#define PFS_BANK_SELECT_BLOCK 0x0400
/** Blocks in one Controller Pak page. */
#define PFS_ONE_PAGE 8
/** Bank of the Pak identity, inode, and directory tables. */
#define PFS_PRIMARY_BANK 0
/** First usable inode entry of banks after the primary bank. */
#define PFS_BANK_START_PAGE 1
/** Pak block address of the identity block. */
#define PFS_ID_BLOCK 1
/** Error result reporting that the Pak differs from the one the handle identifies. */
#define PFS_ERR_NEW_PACK 2
/** Error result reporting an inconsistent inode table or directory. */
#define PFS_ERR_INCONSISTENT 3
/** Error result reporting an invalid argument, handle, or missing file. */
#define PFS_ERR_INVALID 5
/** File system operation flag that reads. */
#define PFS_READ 0
/** File system operation flag that writes. */
#define PFS_WRITE 1
/** OSPfs status bit set after successful initialisation. */
#define PFS_INITIALIZED 1
/** Error result reporting that the Pak has too few free pages. */
#define PFS_DATA_FULL 7
/** Inode value that ends the page chain of a file. */
#define PFS_EOF 1
/** Inode value of a free page. */
#define PFS_PAGE_NOT_USED 3
/** Inode entries in one bank. */
#define PFS_INODE_SIZE_PER_PAGE 128

/** One inode entry, as a bank and page pair or as a 16-bit value. */
typedef union {
    /** Bank and page view of the entry. */
    struct {
        u8 bank; /*!< Bank of the next page. */
        u8 page; /*!< Page of the next page within the bank. */
    } inode_t;   /*!< Bank and page view. */
    u16 ipage;   /*!< Combined value; small values are PFS_EOF or PFS_PAGE_NOT_USED. */
} __OSInodeUnit;

/** Inode table of one Controller Pak bank. */
typedef struct {
    __OSInodeUnit inode_page[PFS_INODE_SIZE_PER_PAGE]; /*!< Next-page entry of every page. */
} __OSInode;

/** One 32-byte Controller Pak directory entry. */
typedef struct {
    u32 game_code;            /*!< Game code of the file owner. */
    u16 company_code;         /*!< Company code of the file owner. */
    __OSInodeUnit start_page; /*!< First page of the file. */
    u8 status;                /*!< Directory entry status byte. */
    s8 reserved;              /*!< Byte at offset 9 that the Pak directory format requires. */
    u16 data_sum;             /*!< Data checksum field of the entry. */
    u8 ext_name[4];           /*!< File extension name. */
    u8 game_name[16];         /*!< File name. */
} __OSDir;

/** Controller Pak file system handle. */
typedef struct {
    s32 status;           /*!< Handle status bits, including PFS_INITIALIZED. */
    OSMesgQueue *queue;   /*!< SI completion queue used for Pak transfers. */
    s32 channel;          /*!< Controller port of the Pak. */
    u8 id[BLOCKSIZE];     /*!< Copy of the identity block, compared to detect a changed Pak. */
    u8 label[BLOCKSIZE];  /*!< Pak label block. */
    s32 version;          /*!< File system version from the identity block. */
    s32 dir_size;         /*!< Number of directory entries. */
    s32 inode_table;      /*!< Block address of the first inode table. */
    s32 minode_table;     /*!< Block address of the mirror inode table. */
    s32 dir_table;        /*!< Block address of the directory. */
    s32 inode_start_page; /*!< First page of bank zero available to files. */
    u8 banks;             /*!< Number of banks on the Pak. */
    u8 activebank;        /*!< Bank last selected on the Pak. */
} OSPfs;

/** Select the active bank of a Pak by writing it to the bank-select block.
 * @param pfs Handle whose activebank is written.
 * @return Zero on success or the __osContRamWrite error.
 * @ghidraAddress USA: 0x8008c6cc
 */
s32 __osPfsSelectBank(OSPfs *pfs);

/** Check that the Pak on the port matches the identity stored in the handle.
 * Bank zero is selected first when another bank is active, and a first read that reports
 * PFS_ERR_NEW_PACK is retried once.
 * @param pfs Initialised handle.
 * @return Zero when the identity block matches, PFS_ERR_NEW_PACK on a difference, or a
 * bank-selection or read error.
 * @ghidraAddress USA: 0x8008c2b0
 */
s32 __osCheckId(OSPfs *pfs);

/** Add the byte sums of the eight blocks of one page to a running sum.
 * The bank is selected before the reads, and bank zero is selected again afterwards.
 * @param pfs Handle whose activebank is changed.
 * @param page Page within the bank.
 * @param sum Running 16-bit sum, increased by each block sum.
 * @param bank Bank of the page.
 * @return Zero on success, the first read error, or the error of the final bank selection.
 * @ghidraAddress USA: 0x8008cfe8
 */
s32 __osBlockSum(OSPfs *pfs, u8 page, u16 *sum, u8 bank);

/** Follow the inode chain of a file to its next page, reading another bank table when needed.
 * @param pfs Initialised handle.
 * @param bank Bank of the table in inode; updated when another bank is read.
 * @param inode Inode table buffer of the current bank.
 * @param page Current page on entry; receives the next page.
 * @return Zero for a valid next page, PFS_ERR_INVALID at PFS_EOF, PFS_ERR_INCONSISTENT for
 * another invalid entry, or an inode read error.
 * @ghidraAddress USA: 0x8008d0e0
 */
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

/** Write one block of data to each of the eight blocks of a page.
 * The bank is selected first, and bank zero is selected again afterwards. The final selection
 * result replaces a block-write error.
 * @param pfs Handle whose activebank is changed.
 * @param page Page within the bank.
 * @param buffer Readable BLOCKSIZE-byte block written to every block of the page.
 * @param bank Bank of the page.
 * @return The first bank-selection error, or the result of the final bank selection.
 * @ghidraAddress USA: 0x8008b418
 */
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

/** Change the number of pages of an existing Controller Pak file.
 * The size is rounded up to whole pages of PFS_ONE_PAGE blocks.
 * @param pfs Initialised Controller Pak handle.
 * @param companyCode Company code of the file; zero is invalid.
 * @param gameCode Game code of the file; zero is invalid.
 * @param gameName Optional sixteen-byte game name, or null to ignore it.
 * @param extensionName Optional four-byte extension name, or null to ignore it.
 * @param byteCount New file size in bytes; a size of zero pages is invalid.
 * @return Zero on success, PFS_ERR_INVALID for zero codes, an uninitialised handle, a missing
 * file, or a zero size, PFS_ERR_NEW_PACK for changed media, PFS_DATA_FULL when too few pages
 * are free, PFS_ERR_INCONSISTENT for a damaged page chain, or a transfer error.
 * @ghidraAddress USA: 0x8008e0a0
 */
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
/** Parameters of the five-bit Pak address CRC. */
enum {
    CONT_ADDRESS_BITS = 11,            /*!< Address bits covered by the CRC. */
    CONT_ADDRESS_CRC_BITS = 5,         /*!< Width of the CRC. */
    CONT_ADDRESS_CRC_POLYNOMIAL = 0x15 /*!< Feedback polynomial without its top term. */
};

/** Calculate the five-bit CRC of an eleven-bit Pak block address.
 * @param address Block address in its low eleven bits.
 * @return The CRC in the low five bits.
 * @ghidraAddress USA: 0x8008b860
 */
u8 __osContAddressCrc(u16 address);

/* Data CRC uses x^8 + x^7 + x^2 + 1. */
/** Parameters of the eight-bit Pak data CRC. */
enum {
    CONT_DATA_CRC_BITS = 8,          /*!< Width of the CRC and bits per data byte. */
    CONT_DATA_CRC_POLYNOMIAL = 0x85, /*!< Feedback polynomial without its top term. */
    CONT_DATA_CRC_HIGH_BIT = 0x80    /*!< CRC bit that selects the feedback. */
};

/** Calculate the eight-bit CRC of one Pak block, followed by one implicit zero byte.
 * @param data Readable BLOCKSIZE-byte block.
 * @return The data CRC.
 * @ghidraAddress USA: 0x8008b910
 */
u8 __osContDataCrc(u8 *data);

/** Start reading the buttons and sticks of every controller.
 * A read-button request packet is written first unless it was the last command. The response
 * is read with a PIF read DMA whose completion arrives on the SI event queue.
 * @param queue SI completion queue, received from after the packet write.
 * @return The result of the read DMA start; zero on success, minus one when the SI is busy.
 * @ghidraAddress USA: 0x8008a630
 */
s32 osContStartReadData(OSMesgQueue *queue);

/** Start a status query of every controller.
 * A status request packet is written first unless it was the last command. The response is
 * read with a PIF read DMA whose completion arrives on the SI event queue.
 * @param queue SI completion queue, received from after the packet write.
 * @return The result of the read DMA start; zero on success, minus one when the SI is busy.
 * @ghidraAddress USA: 0x8008a410
 */
s32 osContStartQuery(OSMesgQueue *queue);

/** 64-byte PIF RAM image exchanged by SI DMA. */
typedef struct {
    u32 ramarray[15]; /*!< Command and response bytes of the controller channels. */
    u32 pifstatus;    /*!< PIF control word; CONT_CMD_EXE requests command execution. */
} OSPifRam;

/** PIF RAM image, as a packet or as sixteen words. */
typedef union {
    OSPifRam packet;                           /*!< Packet view. */
    u32 words[sizeof(OSPifRam) / sizeof(u32)]; /*!< Word view used to clear or fill the image. */
} ControllerPifRamBuffer;

/** Read-button request and response of one controller channel. */
typedef struct {
    u8 nop;     /*!< CONT_CMD_NOP filler before the request. */
    u8 txsize;  /*!< Transmit byte count, CONT_CMD_READ_BUTTON_TX. */
    u8 rxsize;  /*!< Receive byte count, with channel errors in its top two bits. */
    u8 cmd;     /*!< CONT_CMD_READ_BUTTON. */
    u16 button; /*!< Button bits of the response, the CONT values. */
    s8 stickX;  /*!< Horizontal stick position of the response. */
    s8 stickY;  /*!< Vertical stick position of the response. */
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

/** Status request and response of one controller channel. */
typedef struct {
    u8 nop;         /*!< CONT_CMD_NOP filler before the request. */
    u8 txsize;      /*!< Transmit byte count, CONT_CMD_REQUEST_STATUS_TX. */
    u8 rxsize;      /*!< Receive byte count, with channel errors in its top two bits. */
    u8 cmd;         /*!< Status request command. */
    u8 typeLow;     /*!< Low byte of the device type in the response. */
    u8 typeHigh;    /*!< High byte of the device type in the response. */
    u8 status;      /*!< Device status byte of the response. */
    u8 trailingNop; /*!< CONT_CMD_NOP filler after the response. */
} __OSContRequesFormat;

/** Button and stick reading of one controller. */
typedef struct {
    u16 button; /*!< Pressed buttons, the CONT values. */
    s8 stickX;  /*!< Horizontal stick position. */
    s8 stickY;  /*!< Vertical stick position. */
    u8 error;   /*!< Channel error bits. A nonzero value means the other fields are not updated. */
} OSContPad;

/** A button. */
#define CONT_A 0x8000
/** B button. */
#define CONT_B 0x4000
/** Z trigger. */
#define CONT_G 0x2000
/** Start button. */
#define CONT_START 0x1000
/** Control pad up. */
#define CONT_UP 0x0800
/** Control pad down. */
#define CONT_DOWN 0x0400
/** Control pad left. */
#define CONT_LEFT 0x0200
/** Control pad right. */
#define CONT_RIGHT 0x0100
/** L trigger. */
#define CONT_L 0x0020
/** R trigger. */
#define CONT_R 0x0010
/** C up button. */
#define CONT_E 0x0008
/** C down button. */
#define CONT_D 0x0004
/** C left button. */
#define CONT_C 0x0002
/** C right button. */
#define CONT_F 0x0001

/** Channel error bits in the receive byte count of a response. */
#define CHNL_ERR_MASK 0xC0
/** Extract the channel error bits of a response, shifted to bits two and three.
 * @param format Response record with an rxsize member.
 */
#define CHNL_ERR(format) (((format).rxsize & CHNL_ERR_MASK) >> 4)

/** Decode the read-button responses in the controller PIF buffer.
 * Each pad receives the channel error bits, and the button and stick fields only without error.
 * @param pads Writable array of g_bControllerChannelCount pad records.
 * @ghidraAddress USA: 0x8008a6f4
 */
void osContGetReadData(OSContPad *pads);

/** Number of controller channels in PIF packets, set to MAXCONTROLLERS by osContInit.
 * @ghidraAddress USA: 0x80160909
 */
extern u8 g_bControllerChannelCount;

/** Controller status request command. */
#define CONT_CMD_REQUEST_STATUS 0
/** Transmit byte count of a status request. */
#define CONT_CMD_REQUEST_STATUS_TX 1
/** Receive byte count of a status request. */
#define CONT_CMD_REQUEST_STATUS_RX 3
/** Controller read-button command. */
#define CONT_CMD_READ_BUTTON 1
/** Transmit byte count of a read-button request. */
#define CONT_CMD_READ_BUTTON_TX 1
/** Receive byte count of a read-button request. */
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
/** PIF filler byte that the PIF skips. */
#define CONT_CMD_NOP 0xFF
/** PIF byte that ends the command list. */
#define CONT_CMD_END 0xFE
/** PIF control word value that requests command execution. */
#define CONT_CMD_EXE 1
/** Button field value placed in a read-button request before the response. */
#define CONT_BUTTON_RESPONSE_FILL 0xFFFF
/** Stick field value placed in a read-button request before the response. */
#define CONT_STICK_RESPONSE_FILL (-1)

/** PIF RAM image of controller status and read-button commands.
 * @ghidraAddress USA: 0x801608c8
 */
extern ControllerPifRamBuffer g_adOsControllerPifRam;

/** PIF RAM image of Controller Pak status requests.
 * @ghidraAddress USA: 0x80160958
 */
extern ControllerPifRamBuffer g_adOsPfsPifRam;

/** Command last packed into a PIF request, used to skip rewriting an unchanged request.
 * @ghidraAddress USA: 0x80160908
 */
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

/** Pack a status request for every controller channel into g_adOsControllerPifRam.
 * @param command Request command stored in each channel record.
 * @ghidraAddress USA: 0x8008ab58
 */
void __osPackRequestData(u8 command);

/** Pack a status request for every channel into g_adOsPfsPifRam and record it as last command.
 * @param command Request command stored in each channel record.
 * @ghidraAddress USA: 0x8008dc30
 */
void __osPfsRequestData(u8 command);

/** Pack a read-button request for every controller channel into g_adOsControllerPifRam.
 * @ghidraAddress USA: 0x8008a79c
 */
void __osPackReadData(void);

/** Start an SI DMA of a 64-byte PIF RAM image.
 * Writes flush the data cache of the image first, and reads invalidate it after the start.
 * @param direction OS_READ reads PIF RAM into the image; other values write the image.
 * @param dramAddress RDRAM PIF RAM image.
 * @return Zero after starting the DMA, or minus one when the SI is busy.
 * @ghidraAddress USA: 0x8008a4c0
 */
s32 __osSiRawStartDma(s32 direction, void *dramAddress);

/** CP0 Status bit that enables interrupts. */
#define SR_IE 0x00000001U
/** CP0 Status interrupt mask bit of the RCP interrupt line. */
#define SR_IBIT3 0x00000400U

/** Status of one controller port. */
typedef struct {
    u16 type;  /*!< Device type reported by the controller. */
    u8 status; /*!< Device status byte reported by the controller. */
    u8 error;  /*!< Channel error bits; CONT_NO_RESPONSE_ERROR marks an empty port. */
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

/** Decode the status responses in g_adOsControllerPifRam.
 * Records of ports with channel errors receive only the error bits.
 * @param presentMask Receives one bit per port whose response lacks channel errors.
 * @param status Writable array of g_bControllerChannelCount status records.
 * @ghidraAddress USA: 0x8008aa88
 */
void __osContGetInitData(u8 *presentMask, OSContStatus *status);

/** Decode the status responses in g_adOsPfsPifRam.
 * Records of ports with channel errors receive only the error bits.
 * @param presentMask Receives one bit per port whose response lacks channel errors.
 * @param status Writable array of g_bControllerChannelCount status records.
 * @ghidraAddress USA: 0x8008dd2c
 */
void __osPfsGetInitData(u8 *presentMask, OSContStatus *status);

/** Decode the controller status responses of the last osContStartQuery.
 * @param status Writable array of g_bControllerChannelCount status records.
 * @ghidraAddress USA: 0x8008a494
 */
void osContGetQuery(OSContStatus *status);

/** Sum bytes modulo 65536.
 * @param data Readable bytes.
 * @param length Number of bytes to sum.
 * @return The low sixteen bits of the byte sum.
 * @ghidraAddress USA: 0x8008b9e0
 */
u16 __osSumcalc(const u8 *data, s32 length);

/** Bytes of the Pak identity block covered by its checksums. */
enum {
    PFS_ID_CHECKSUM_DATA_BYTES = 28 /*!< Byte count summed as fourteen 16-bit words. */
};

/** Calculate the sum and inverted sum of the first fourteen words of a Pak identity block.
 * @param data Readable identity block.
 * @param sum Receives the 16-bit sum of the words.
 * @param inverseSum Receives the 16-bit sum of the inverted words.
 * @return Zero.
 * @ghidraAddress USA: 0x8008ba3c
 */
s32 __osIdCheckSum(u16 *data, u16 *sum, u16 *inverseSum);

/** Uncached RSP status register. */
#define SP_STATUS_REG (*(volatile u32 *)0xA4040010)
/** Uncached RSP memory address register of SP DMA. */
#define SP_MEM_ADDR_REG (*(volatile u32 *)0xA4040000)
/** Uncached RDRAM address register of SP DMA. */
#define SP_DRAM_ADDR_REG (*(volatile u32 *)0xA4040004)
/** Uncached SP DMA length register that starts a transfer from RDRAM to RSP memory. */
#define SP_RD_LEN_REG (*(volatile u32 *)0xA4040008)
/** Uncached SP DMA length register that starts a transfer from RSP memory to RDRAM. */
#define SP_WR_LEN_REG (*(volatile u32 *)0xA404000C)

/** Start an SP DMA between RSP memory and RDRAM.
 * @param direction OS_READ copies RSP memory to RDRAM; other values copy RDRAM to RSP memory.
 * @param spAddress RSP memory address.
 * @param dramAddress RDRAM address, translated to a physical address.
 * @param size Number of bytes to transfer.
 * @return Zero after starting the DMA, or minus one when the SP is busy.
 * @ghidraAddress USA: 0x800894e0
 */
s32 __osSpRawStartDma(s32 direction, u32 spAddress, void *dramAddress, u32 size);

/** Uncached SI status register. */
#define SI_STATUS_REG (*(volatile u32 *)0xA4800018)
/** Uncached RDRAM address register of SI DMA. */
#define SI_DRAM_ADDR_REG (*(volatile u32 *)0xA4800000)
/** Uncached SI register that starts a 64-byte DMA from PIF RAM to RDRAM. */
#define SI_PIF_ADDR_RD64B_REG (*(volatile u32 *)0xA4800004)
/** Uncached SI register that starts a 64-byte DMA from RDRAM to PIF RAM. */
#define SI_PIF_ADDR_WR64B_REG (*(volatile u32 *)0xA4800010)
/** Physical address of PIF RAM. */
#define PIF_RAM_START 0x1FC007C0U
/** Uncached AI status register. */
#define AI_STATUS_REG (*(volatile u32 *)0xA450000C)
/** Uncached AI DMA RDRAM address register. */
#define AI_DRAM_ADDR_REG (*(volatile u32 *)0xA4500000)
/** Uncached AI DMA length register. */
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

/** Nonzero when the previous AI buffer ended at 0x2000 modulo 0x4000.
 * osAiSetNextBuffer then starts the next buffer 0x2000 bytes lower.
 * @ghidraAddress USA: 0x8009a908
 */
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

/** Uncached PI status register. */
#define PI_STATUS_REG (*(volatile u32 *)0xA4600010)
/** Uncached PI DMA RDRAM address register. */
#define PI_DRAM_ADDR_REG (*(volatile u32 *)0xA4600000)
/** Uncached PI DMA device address register. */
#define PI_CART_ADDR_REG (*(volatile u32 *)0xA4600004)
/** Uncached PI DMA length register that starts a transfer from RDRAM to the device. */
#define PI_RD_LEN_REG (*(volatile u32 *)0xA4600008)
/** Uncached PI DMA length register that starts a transfer from the device to RDRAM. */
#define PI_WR_LEN_REG (*(volatile u32 *)0xA460000C)
/** PI status bit set while a DMA is in progress. */
#define PI_STATUS_DMA_BUSY 0x01
/** PI status bit set while a direct I/O access is in progress. */
#define PI_STATUS_IO_BUSY 0x02
/** PI handle type of cartridge ROM. */
#define DEVICE_TYPE_CART 0
/** PI handle type of the 64DD disk drive. */
#define DEVICE_TYPE_64DD 2
/** PI timing domain one. */
#define PI_DOMAIN1 0
/** PI timing domain two. */
#define PI_DOMAIN2 1
/** Physical base of cartridge ROM in PI domain one. */
#define PI_DOM1_ADDR2 0x10000000U
/** Physical base of the 64DD registers in PI domain two. */
#define PI_DOM2_ADDR1 0x05000000U
/** Uncached PI domain two latency register. */
#define PI_BSD_DOM2_LAT_REG (*(volatile u32 *)0xA4600024)
/** Uncached PI domain two pulse-width register. */
#define PI_BSD_DOM2_PWD_REG (*(volatile u32 *)0xA4600028)
/** Uncached PI domain two page-size register. */
#define PI_BSD_DOM2_PGS_REG (*(volatile u32 *)0xA460002C)
/** Uncached PI domain two release-duration register. */
#define PI_BSD_DOM2_RLS_REG (*(volatile u32 *)0xA4600030)

/** PI domain two timing of the 64DD handle. */
enum {
    LEO_PI_LATENCY = 3,   /*!< Latency register value. */
    LEO_PI_PULSE = 6,     /*!< Pulse-width register value. */
    LEO_PI_PAGE_SIZE = 6, /*!< Page-size register value. */
    LEO_PI_RELEASE = 2    /*!< Release-duration register value. */
};

/** PI handle of the 64DD disk drive, filled by osLeoDiskInit.
 * @ghidraAddress USA: 0x80161e28
 */
extern OSPiHandle g_piDiskDriveHandle;

/** PI handle that the disk interrupt handler uses, set by osLeoDiskInit.
 * @ghidraAddress USA: 0x80161e9c
 */
extern OSPiHandle *g_pDiskInterruptHandle;

/** Initialise and register the PI handle of the 64DD disk drive.
 * Program the domain two timing registers, clear the transfer state, and link the handle at the
 * head of the registered handle list under interrupt exclusion.
 * @return The disk drive handle.
 * @ghidraAddress USA: 0x80090710
 */
OSPiHandle *osLeoDiskInit(void);

/** Mask of the latency field of the first cartridge word. */
#define PI_ROM_LATENCY_MASK 0xFFU
/** Shift of the pulse-width field of the first cartridge word. */
#define PI_ROM_PULSE_SHIFT 8
/** Mask of the pulse-width field after shifting. */
#define PI_ROM_PULSE_MASK 0xFFU
/** Shift of the page-size field of the first cartridge word. */
#define PI_ROM_PAGE_SIZE_SHIFT 16
/** Mask of the page-size field after shifting. */
#define PI_ROM_PAGE_SIZE_MASK 0xFU
/** Shift of the release-duration field of the first cartridge word. */
#define PI_ROM_RELEASE_SHIFT 20
/** Mask of the release-duration field after shifting. */
#define PI_ROM_RELEASE_MASK 0xFU

/** Initialise and register the PI handle of cartridge ROM on the first call.
 * Read the timing fields from the first cartridge word, clear the transfer state, and link the
 * handle at the head of the registered handle list under interrupt exclusion. Later calls
 * return the initialised handle without changes.
 * @return The cartridge ROM handle.
 * @ghidraAddress USA: 0x80090620
 */
OSPiHandle *osCartRomInit(void);

/** Uncached RSP program counter register. */
#define SP_PC_REG (*(volatile u32 *)0xA4080000)
/** SP status write bit that requests a yield. */
#define SP_SET_YIELD 0x400
/** SP status write bit that clears halt and starts the RSP. */
#define SP_CLR_HALT 0x1
/** SP status write bit that clears the broke flag. */
#define SP_CLR_BROKE 0x4
/** SP status write bit that clears single-step mode. */
#define SP_CLR_SSTEP 0x20
/** SP status write bit that raises an interrupt on a break instruction. */
#define SP_SET_INTR_BREAK 0x100
/** SP status read bit set while a yield is requested. */
#define SP_STATUS_YIELD 0x80
/** SP status read bit set after the task has yielded. */
#define SP_STATUS_YIELDED 0x100
/** Base of the cached unmapped kernel segment. */
#define K0BASE 0x80000000U
/** Base of the uncached unmapped kernel segment. */
#define K1BASE 0xA0000000U
/** Base of the mapped kernel segment. */
#define K2BASE 0xC0000000U
/** Convert an unmapped kernel address from K0BASE or K1BASE to a physical address.
 * @param address Unmapped kernel address.
 */
#define KDM_TO_PHYS(address) ((u32)(unsigned long)(address) & 0x1FFFFFFFU)

/** RSP task descriptor. */
typedef struct {
    u32 type;              /*!< Task type. */
    u32 flags;             /*!< Task flags, including OS_TASK_YIELDED and OS_TASK_LOADABLE. */
    u64 *ucode_boot;       /*!< Boot microcode loaded into RSP instruction memory. */
    u32 ucode_boot_size;   /*!< Size of the boot microcode in bytes. */
    u64 *ucode;            /*!< Task microcode. */
    u32 ucode_size;        /*!< Size of the task microcode in bytes. */
    u64 *ucode_data;       /*!< Task microcode data. */
    u32 ucode_data_size;   /*!< Size of the microcode data in bytes. */
    u64 *dram_stack;       /*!< RDRAM stack of the microcode. */
    u32 dram_stack_size;   /*!< Size of the RDRAM stack in bytes. */
    u64 *output_buff;      /*!< Output buffer of the microcode. */
    u64 *output_buff_size; /*!< Location receiving the output length; translated when nonnull. */
    u64 *data_ptr;         /*!< Task input data, such as a display list. */
    u32 data_size;         /*!< Size of the task input data in bytes. */
    u64 *yield_data_ptr;   /*!< Buffer receiving the state of a yielded task. */
    u32 yield_data_size;   /*!< Size of the yield buffer in bytes. */
} OSTask_t;

/** RSP task descriptor aligned to eight bytes. */
typedef union {
    OSTask_t t;                    /*!< Task descriptor. */
    s64 force_structure_alignment; /*!< Member that forces 64-bit alignment. */
} OSTask;

/** Result of osSpTaskYielded, OS_TASK_YIELDED or zero. */
typedef u32 OSYieldResult;

/** Task flag set when the task yielded. */
#define OS_TASK_YIELDED 0x1
/** Task flag cleared by osSpTaskYielded when a yield was requested. */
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

/** Wait until the SP is idle, then start the loaded task.
 * The status write clears halt, broke, and single-step and enables the break interrupt.
 * @param task Loaded task; unused.
 * @ghidraAddress USA: 0x8008941c
 */
void osSpTaskStartGo(OSTask *task);

/** Report whether the running RSP task yielded.
 * When a yield was requested, the yielded result is added to the task flags and
 * OS_TASK_DP_WAIT is cleared.
 * @param task Task whose flags are updated.
 * @return OS_TASK_YIELDED when the SP status reports a yield, otherwise zero.
 * @ghidraAddress USA: 0x80089590
 */
OSYieldResult osSpTaskYielded(OSTask *task);

/** Report whether the AI DMA queue is full.
 * @return One when bit 31 of AI_STATUS_REG is set, otherwise zero.
 * @ghidraAddress USA: 0x80089140
 */
s32 __osAiDeviceBusy(void);

/** Set the RSP program counter while the RSP is halted.
 * @param pc RSP instruction memory address.
 * @return Zero after the write, or minus one when the RSP is not halted.
 * @ghidraAddress USA: 0x800894a0
 */
s32 __osSpSetPc(u32 pc);

/** Report whether the SP has a DMA pending or in progress, or its I/O is full.
 * @return One when any of SP status bits two through four is set, otherwise zero.
 * @ghidraAddress USA: 0x80089460
 */
s32 __osSpDeviceBusy(void);

/** Report whether the SI has a DMA or I/O access in progress.
 * @return One when either of SI status bits zero and one is set, otherwise zero.
 * @ghidraAddress USA: 0x8008a390
 */
s32 __osSiDeviceBusy(void);

/** Write a word to an uncached SI-mapped address when the SI is idle.
 * @param deviceAddress Physical address, combined with K1BASE.
 * @param value Word to write.
 * @return Zero after the write, or minus one when the SI is busy.
 * @ghidraAddress USA: 0x8008a3c0
 */
s32 __osSiRawWriteIo(u32 deviceAddress, u32 value);

/** Read a word from an uncached SI-mapped address when the SI is idle.
 * @param deviceAddress Physical address, combined with K1BASE.
 * @param value Receives the word.
 * @return Zero after the read, or minus one when the SI is busy.
 * @ghidraAddress USA: 0x8008a340
 */
s32 __osSiRawReadIo(u32 deviceAddress, u32 *value);

/** Read a cartridge ROM word after polling until PI DMA and I/O are idle.
 * @param deviceOffset Offset combined with g_pRomBaseAddress and K1BASE.
 * @param value Receives the word.
 * @return Zero after the read. Polling does not time out.
 * @ghidraAddress USA: 0x80090120
 */
s32 osPiRawReadIo(u32 deviceOffset, u32 *value);

/** Start a cartridge PI DMA after polling until PI DMA and I/O are idle.
 * @param direction OS_READ copies from the cartridge to RDRAM; OS_WRITE copies to the cartridge.
 * @param deviceAddress Offset combined with g_pRomBaseAddress.
 * @param dramAddress RDRAM address, translated to a physical address.
 * @param size Number of bytes to transfer.
 * @return Zero after starting the DMA, or minus one for another direction after the address
 * registers are written.
 * @ghidraAddress USA: 0x80090310
 */
s32 osPiRawStartDma(s32 direction, u32 deviceAddress, void *dramAddress, u32 size);

/** Cartridge ROM base address that the IPL3 stores at boot.
 * @ghidraAddress USA: 0x80000308
 */
extern void *g_pRomBaseAddress;

/** Return the SI access token to its queue without blocking.
 * @ghidraAddress USA: 0x8008a604
 */
void __osSiRelAccess(void);

/** Nonzero after __osSiCreateAccessQueue has created the SI access queue.
 * @ghidraAddress USA: 0x8009b6c8
 */
extern s32 g_nSiAccessQueueInitialized;

/** Create the single-message SI access queue and post its access token.
 * @ghidraAddress USA: 0x8008a570
 */
void __osSiCreateAccessQueue(void);

/** Wait for the SI access token, creating the access queue on first use.
 * @ghidraAddress USA: 0x8008a5c0
 */
void __osSiGetAccess(void);

/** Nonzero after __osPiCreateAccessQueue has created the PI access queue.
 * @ghidraAddress USA: 0x8009b808
 */
extern s32 g_nPiAccessQueueInitialized;

/** Create the single-message PI access queue and post its access token.
 * @ghidraAddress USA: 0x800916c0
 */
void __osPiCreateAccessQueue(void);

/** Wait for the PI access token, creating the access queue on first use.
 * @ghidraAddress USA: 0x80091710
 */
void __osPiGetAccess(void);

/** Return the PI access token to its queue without blocking.
 * @ghidraAddress USA: 0x80091754
 */
void __osPiRelAccess(void);

/** Write the SP status register.
 * @param status SP status write bits.
 * @ghidraAddress USA: 0x80089490
 */
void __osSpSetStatus(u32 status);

/** Read the SP status register.
 * @return The SP status read bits.
 * @ghidraAddress USA: 0x80089610
 */
u32 __osSpGetStatus(void);

/** Request that the running RSP task yield.
 * @ghidraAddress USA: 0x80089570
 */
void osSpTaskYield(void);

#endif
