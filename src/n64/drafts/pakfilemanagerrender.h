#ifndef XG1_N64_DRAFTS_PAKFILEMANAGERRENDER_H
#define XG1_N64_DRAFTS_PAKFILEMANAGERRENDER_H

#include "n64/drafts/pakfilemanager.h"
#include "n64/drafts/paklist.h"

/** File-manager title and capacity-label placement in screen pixels. */
enum {
    PAK_FILE_PANEL_TITLE_TEXT = 38,      /*!< Localised Controller Pak title with port argument. */
    PAK_FILE_PANEL_FREE_TEXT = 24,       /*!< Localised Free Notes label. */
    PAK_FILE_PANEL_REQUIRED_TEXT = 39,   /*!< Localised Wanted label. */
    PAK_FILE_PANEL_PORT_TEXT_UNITS = 10, /*!< Temporary wide-number buffer capacity. */
    PAK_FILE_PANEL_WIDTH = 320,          /*!< Width of the centred title region. */
    PAK_FILE_PANEL_TITLE_Y = 32,         /*!< Title baseline region origin. */
    PAK_FILE_PANEL_FONT_HEIGHT = 16,     /*!< Title and widget font pixel height. */
    PAK_FILE_PANEL_STATUS_FONT_HEIGHT = 5, /*!< Footer label font pixel height. */
    PAK_FILE_PANEL_STATUS_X = 256,         /*!< Right-aligned footer region origin. */
    PAK_FILE_PANEL_FREE_Y = 192,           /*!< Available-note label baseline region origin. */
    PAK_FILE_PANEL_REQUIRED_Y = 208,       /*!< Required-note label baseline region origin. */
    PAK_FILE_PANEL_REGION_EXTENT = 1,      /*!< Footer region width and height, and title height. */
    PAK_FILE_PANEL_PAGE_BYTES = 256        /*!< Bytes represented by one displayed Pak note. */
};

/** Default grey text in the font's low-byte-red colour representation. */
#define PAK_FILE_PANEL_DEFAULT_COLOR 0x00c0c0c0U
/** Yellow selected-widget colour, with opaque high alpha byte. */
#define PAK_FILE_PANEL_SELECTED_COLOR 0xff00ffffU
/** Red warning text, with opaque high alpha byte. */
#define PAK_FILE_PANEL_WARNING_COLOR 0xff4040ffU

/** Centred title region, font, colour, opacity, and wide-string commands.
 * @ghidraAddress USA: 0x8004c744
 */
extern const char g_szPakFilePanelTitleFormat[];
/** Alignment, region, label, separator, and signed-decimal commands for available notes.
 * @ghidraAddress USA: 0x8004c754
 */
extern const char g_szPakFilePanelFreeFormat[];
/** Single byte-string space separating a capacity label from its decimal count.
 * @ghidraAddress USA: 0x8004c75c
 */
extern const char g_szPakFilePanelSeparator[];
/** Region, label, separator, and signed-decimal commands for required notes.
 * @ghidraAddress USA: 0x8004c760
 */
extern const char g_szPakFilePanelRequiredFormat[];

/**
 * Draw the original file-manager panel backdrop with the supplied fade opacity.
 * @param opacity Panel fade in the range zero through 255.
 * @pre Graphics state and command storage are initialised for the panel's draw calls.
 * @ghidraAddress USA: 0x80073800
 */
void DrawControllerPakFileManagerBackdrop(s32 opacity);

/**
 * Render the Pak title, directory widgets, available notes, and optional required notes.
 * Search requests backward for the nearest file-manager operation and capture its signed
 * byte requirement. Only a positive requirement triggers a sixteen-row scan for reclaimable
 * matching-save bytes and occupied foreign slots. Draw the backdrop and one-based port title,
 * configure shared widget style, then render entry layers. Footer warning colour applies when
 * free plus reclaimable bytes are below the requirement or all sixteen slots are foreign.
 * Available notes use signed division by 256; a positive requirement also draws Wanted notes.
 * Requests and rows are sampled before graphics callbacks. Opacity and free bytes are reread
 * at their original later draw points. Shared widget style persists after the call.
 * @param context Opaque screen context forwarded to RenderMenuEntryLayers.
 * @pre Stack index is minus one or a valid request index. Directory rows and runtime are
 * initialised. Displayed port is zero through three. Graphics, localisation, substitution,
 * formatting, and widget services run synchronously with sufficient storage. Byte sums retain
 * the original wrapping signed 32-bit interpretation. The port-number buffer is temporary.
 * @ghidraAddress USA: 0x80074608
 */
void RenderControllerPakFileManagerScreen(void *context);

#endif
