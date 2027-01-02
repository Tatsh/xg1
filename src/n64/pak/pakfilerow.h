#ifndef XG1_N64_PAKFILEROW_H
#define XG1_N64_PAKFILEROW_H

/**
 * @file
 * Displayed Controller Pak directory rows, their text formats, and the row widget.
 */

#include "n64/frontend/menuentry.h"
#include "n64/libultra/include/pfsfilestate.h"

/** Directory dimensions, callback events, and file-list text layout. */
enum {
    PAK_FILE_ROW_COUNT = 16,        /*!< Slots in the displayed Controller Pak directory. */
    PAK_FILE_ROW_INITIALIZE = 0,    /*!< Initialisation event, ignored by a directory row. */
    PAK_FILE_ROW_RELEASE = 1,       /*!< Release event, ignored by a directory row. */
    PAK_FILE_ROW_UPDATE = 2,        /*!< Synchronise disabled and selected flags. */
    PAK_FILE_ROW_BACKGROUND = 3,    /*!< Background geometry pass, ignored by a directory row. */
    PAK_FILE_ROW_SPRITES = 4,       /*!< Sprite pass, ignored by a directory row. */
    PAK_FILE_ROW_TEXT_QUADS = 5,    /*!< Font-quad pass, ignored by a directory row. */
    PAK_FILE_ROW_RENDER_TEXT = 6,   /*!< Draw the row during the frontend text pass. */
    PAK_FILE_ROW_OVERLAY = 7,       /*!< Final overlay pass, ignored by a directory row. */
    PAK_FILE_ROW_BUTTON_PRESS = 8,  /*!< Test newly pressed controller buttons. */
    PAK_FILE_ROW_A_BUTTON = 0x8000, /*!< N64 A-button bit in the callback's button mask. */
    PAK_FILE_ROW_START_BUTTON = 0x1000, /*!< N64 Start-button bit in the callback's mask. */
    PAK_FILE_ROW_NAME_CHARACTERS = 16,  /*!< Encoded game-name bytes read even after an end code. */
    PAK_FILE_ROW_FONT_HEIGHT = 5,       /*!< Pixel height selected before drawing the row. */
    PAK_FILE_ROW_NUMBER_X = 64,         /*!< Right-aligned one-based displayed-row origin. */
    PAK_FILE_ROW_NAME_X = 96,           /*!< Left edge of the file-name region. */
    PAK_FILE_ROW_PAGES_X = 256,         /*!< Right-aligned allocated-page count origin. */
    PAK_FILE_ROW_REGION_EXTENT = 1,     /*!< Width and height arguments for each text region. */
    PAK_FILE_ROW_PAGE_SHIFT = 8, /*!< Divide allocated byte size by the 256-byte page size. */
    PAK_FILE_ROW_BASELINE_NUMERATOR = 2,  /*!< Baseline offset as a fraction of entry height. */
    PAK_FILE_ROW_BASELINE_DENOMINATOR = 3 /*!< Denominator of the baseline-height fraction. */
};

/** Complete directory row; native alignment separates its slot byte from SDK file state. */
typedef struct {
    s32 present;      /*!< Nonzero after a successful directory-slot read. */
    s32 matchesSave;  /*!< Company, game, extension, and name match this game's save identity. */
    u8 directorySlot; /*!< Original SDK slot, retained when successful entries are compacted. */
    OSPfsState state; /*!< SDK identity and allocated-byte information for the file. */
} ControllerPakFileRow;

/** Displayed directory, populated by ListControllerPakFiles. @ghidraAddress USA: 0x8016ef48 */
extern ControllerPakFileRow g_adControllerPakFileRows[PAK_FILE_ROW_COUNT];
/** Shadow, height, RGB, and alpha commands. @ghidraAddress USA: 0x8004c74c */
extern const char g_szPakFileRowStyle[];
/** Right-aligned displayed-row number, colon, then left alignment.
 * @ghidraAddress USA: 0x8004c768
 */
extern const char g_szPakFileRowNumberFormat[];
/** File-name region and wide-string commands. @ghidraAddress USA: 0x8004c770 */
extern const char g_szPakFileRowNameFormat[];
/** Byte-string separator and extension code-unit commands. @ghidraAddress USA: 0x8004c774 */
extern const char g_szPakFileRowExtensionFormat[];
/** Space and period before a nonempty extension. @ghidraAddress USA: 0x8004c778 */
extern const char g_szPakFileRowExtensionSeparator[];
/** Right-aligned page count, then left alignment. @ghidraAddress USA: 0x8004c77c */
extern const char g_szPakFileRowPagesFormat[];
/** Unselected row RGB. @ghidraAddress USA: 0x8016a500 */
extern u32 g_dwMenuWidgetDefaultTextColorRgb;
/** Selected row RGB. @ghidraAddress USA: 0x80175390 */
extern u32 g_dwMenuWidgetSecondaryTextColorRgb;
/** File-manager panel opacity. @ghidraAddress USA: 0x80097a94 */
extern s32 g_nPakFileManagerOpacity;

/**
 * Update availability, draw a directory row, or accept its A/Start press.
 * Empty rows become disabled and unselected; present rows clear only the disabled flag.
 * Rendering always draws index plus one, independently of the retained SDK directory slot.
 * Present rows also draw the decoded name, optional first extension character, and page count.
 * An unsupported name glyph replaces the buffer with "OTHER GAME." followed by zeros. Decoding
 * continues through all sixteen bytes, including zeros; later glyphs overwrite their positions.
 * Text baseline is entry Y plus two thirds of entry height, with signed division.
 * @param entries Writable menu-entry array that includes the indexed row.
 * @param index Valid row index from zero through fifteen.
 * @param event Callback event; events other than update, text render, and button press have no
 * effect.
 * @param buttons N64 button mask, tested only for the button-press event.
 * @param context Unused frontend callback context.
 * @return One only for a button press that includes A or Start; zero for all other cases.
 * Presence and disabled state are not rechecked by the button-press branch.
 * @pre Directory and menu rows exist at index. Text services and graphics cursor are initialised
 * for rendering. Entry height multiplication has the original wrapping signed interpretation.
 * @ghidraAddress USA: 0x800748e4
 */
s32 HandleControllerPakFileRowEvent(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
