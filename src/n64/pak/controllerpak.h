#ifndef XG1_CONTROLLERPAK_H
#define XG1_CONTROLLERPAK_H

/**
 * @file
 * Controller Pak character codes, accessory states, asynchronous Pak requests, and the dialog and
 * file-manager screen callbacks.
 */

#include "n64/frontend/menuentry.h"
#include "ultratypes.h"

/** Number of controller ports, each with one accessory slot. */
#define CONTROLLER_PORT_COUNT 4
/** Accessory state of an identified Controller Pak that directory, load, and save requests use. */
#define CONTROLLER_PAK_READY 2
/**
 * Accessory state of a usable Controller Pak after the user chose to ignore its lack of free
 * capacity.
 */
#define CONTROLLER_PAK_SAVE_CAPACITY_REJECTED 4
/** Accessory state of a port whose Rumble Pak motor initialised successfully. */
#define CONTROLLER_RUMBLE_PAK_READY 5

/** Character codes of the Controller Pak font used in file and game names. */
enum {
    PAK_FONT_END = 0,            /*!< Terminator of an encoded name. */
    PAK_FONT_SPACE = 0x0F,       /*!< Space, and the encoding of every unsupported character. */
    PAK_FONT_ZERO = 0x10,        /*!< Digit zero; digits one through nine follow in order. */
    PAK_FONT_A = 0x1A,           /*!< Letter A; letters B through Z follow in order. */
    PAK_FONT_EXCLAMATION = 0x34, /*!< Exclamation mark. */
    PAK_FONT_QUOTE,              /*!< Double quotation mark. */
    PAK_FONT_HASH,               /*!< Number sign. */
    PAK_FONT_APOSTROPHE,         /*!< Apostrophe. */
    PAK_FONT_ASTERISK,           /*!< Asterisk. */
    PAK_FONT_PLUS,               /*!< Plus sign. */
    PAK_FONT_COMMA,              /*!< Comma. */
    PAK_FONT_MINUS,              /*!< Hyphen-minus. */
    PAK_FONT_PERIOD,             /*!< Full stop. */
    PAK_FONT_SLASH,              /*!< Slash. */
    PAK_FONT_COLON,              /*!< Colon. */
    PAK_FONT_EQUALS,             /*!< Equals sign. */
    PAK_FONT_QUESTION,           /*!< Question mark. */
    PAK_FONT_AT                  /*!< Commercial at. */
};

/**
 * Convert a Controller Pak font code to an ASCII character.
 *
 * @param character The font code.
 * @return The ASCII digit, upper-case letter, or punctuation mark, zero for the terminator, or
 *     `~` for a code without an ASCII equivalent.
 * @ghidraAddress USA: 0x800706d0
 */
u16 DecodeControllerPakFontCharacter(u8 character);

/**
 * Convert an ASCII character to a Controller Pak font code.
 *
 * Lower-case letters encode as their upper-case codes.
 *
 * @param character The ASCII character.
 * @return The font code, PAK_FONT_END for zero, or PAK_FONT_SPACE for an unsupported character.
 * @ghidraAddress USA: 0x800707bc
 */
u8 EncodeControllerPakNameGlyph(u16 character);

/**
 * Accessory state of each controller port, indexed by port.
 *
 * Port identification writes the PAK_PORT_ states of pakport.h, CONTROLLER_PAK_READY, or
 * CONTROLLER_RUMBLE_PAK_READY. A capacity dialog writes CONTROLLER_PAK_SAVE_CAPACITY_REJECTED.
 *
 * @ghidraAddress USA: 0x8016eee8
 */
extern s32 g_anControllerAccessoryTypes[CONTROLLER_PORT_COUNT];

/** Nonzero after a usable Controller Pak is found during accessory scanning.
 * Port identification sets the flag on success; retries and cancellation do not clear it.
 * @ghidraAddress USA: 0x8016ed34
 */
extern s32 g_nControllerPakFoundThisScan;

/**
 * Find the first port with a usable Controller Pak.
 *
 * @return The lowest port whose accessory state is CONTROLLER_PAK_READY or
 *     CONTROLLER_PAK_SAVE_CAPACITY_REJECTED, or minus one when no port qualifies.
 * @ghidraAddress USA: 0x800713fc
 */
s32 FindUsableControllerPakPort(void);

/** Begin the asynchronous accessory scan and report its result to completion.
 * @param context Unused argument retained by the original interface.
 * @param completion Called after scanning with the operation screen and success result.
 * @ghidraAddress USA: 0x80070f80
 */
void BeginControllerPakPortScan(void *context, void (*completion)(void *, s32));

/** Begin the asynchronous free-capacity check for one usable Pak.
 * @param context Opaque callback context retained for completion.
 * @param completion Called after capacity checking with context and success result.
 * @param port Controller port selected for the check.
 * @param payloadBytes Serialized payload length before Pak page rounding.
 * @ghidraAddress USA: 0x800710a4
 */
void BeginControllerPakCapacityCheck(void *context,
                                     void (*completion)(void *, s32),
                                     s32 port,
                                     u32 payloadBytes);

/** Begin asynchronous save loading and deserialization for one usable Pak.
 * @param context Opaque callback context retained for completion.
 * @param completion Called after loading with context and success result.
 * @param port Controller port selected for the load.
 * @param load Reader called with payload bytes and their signed length.
 * @ghidraAddress USA: 0x80071168
 */
void BeginControllerPakSaveLoad(void *context,
                                void (*completion)(void *, s32),
                                s32 port,
                                s32 (*load)(const u8 *, s32));

/**
 * Widget descriptors of the three Controller Pak dialog buttons, followed by a null callback.
 *
 * The dialog initialiser writes the text, position, and width of each button from the current
 * request, and the frame and renderer size the dialog from the hidden flags of the second and
 * third buttons.
 *
 * @ghidraAddress USA: 0x800975c8
 */
extern MenuEntry g_adPakDialogButtonDescriptors[];

/**
 * Configure the three dialog buttons from the current nested Pak request.
 * Hide button text 29 and absent optional buttons; absent first text uses the default label.
 * Reset dialog fade state, select the first menu entry, and load the dialog artwork.
 * @param context Opaque frontend context forwarded to menu callback initialisation.
 * @pre The Pak request stack index selects a valid record and the menu/resource services are ready.
 * @ghidraAddress USA: 0x80073a0c
 */
void InitializeControllerPakDialogScreen(void *context);

/**
 * Movable resource handle of the dialog background artwork, loaded by the dialog initialiser.
 *
 * @ghidraAddress USA: 0x8015e9d8
 */
extern u16 g_wPakDialogBackgroundResourceHandle;

/**
 * Release the dialog button widgets and free the background artwork resource.
 *
 * @param context Opaque frontend context forwarded to the widget release callbacks.
 * @ghidraAddress USA: 0x80073bc4
 */
void ReleaseControllerPakDialogScreen(void *context);

/** Advance dialog input and opacity, then close the finished nested request.
 * Controller activity resets the timeout counter. A no-storage message chooses its
 * second response automatically after 901 idle updates. Selection starts the fade out;
 * arriving at zero pops the request and restores the Pak operation screen.
 * @param inputs Controller records indexed by the active frontend port.
 * @param active Nonzero permits button selection and the idle timeout response.
 * @pre The current request index and active controller port address valid records.
 * The button list and frontend screen services are initialized.
 * @ghidraAddress USA: 0x80073c00
 */
void UpdateControllerPakDialogScreen(MenuControllerInput *inputs, s32 active);

/**
 * Widget descriptors of the file manager, followed by a null callback.
 *
 * Entries zero through fifteen are directory rows, entry sixteen is the REFRESH button, and entry
 * seventeen is the EXIT button.
 *
 * @ghidraAddress USA: 0x800976b8
 */
extern MenuEntry g_adPakFileManagerFileRowDescriptors[];

/**
 * Release the file-manager widgets.
 *
 * @param context Opaque frontend context forwarded to the widget release callbacks.
 * @ghidraAddress USA: 0x8007426c
 */
void ReleaseControllerPakFileManagerScreen(void *context);

/**
 * Calculate the Controller Pak file size of a payload and its trailing checksum word.
 *
 * @param size The payload length in bytes.
 * @return The payload length plus four, rounded up to a multiple of 256 bytes.
 * @ghidraAddress USA: 0x80070934
 */
u32 CalculateControllerPakFileSize(u32 size);

/**
 * Process queued Controller Pak operations in an endless loop as the worker thread entry point.
 *
 * @param argument Unused thread argument.
 * @ghidraAddress USA: 0x800750a8
 */
void ControllerPakWorkerThreadMain(void *argument);

#endif
