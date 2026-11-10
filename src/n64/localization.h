#ifndef XG1_LOCALIZATION_H
#define XG1_LOCALIZATION_H

#include "ultratypes.h"

/** Packed locale identifiers returned by the menu localisation service. */
enum {
    MENU_LOCALIZATION_GERMAN = 0x64654445U, /*!< German locale deDE. */
    MENU_LOCALIZATION_FRENCH = 0x66724652U  /*!< French locale frFR. */
};

/** Resource handle for the relocated interface string table, or zero when unavailable.
 * @ghidraAddress USA: 0x80095f5c
 */
extern u16 g_wInterfaceStringTableResourceHandle;

/** Resolve a localised 16-bit string through the loaded table's relative-offset array.
 * @param stringIndex Valid entry in the active interface string table.
 * @return String pointer, or null when the table resource handle is zero.
 * @pre A nonzero handle resolves to a readable table with a valid selected offset and string.
 * The returned storage belongs to the resource and remains valid while the resource is resident.
 * @ghidraAddress USA: 0x8005d840
 */
u16 *ResolveLocalizedMenuText(u32 stringIndex);

#endif
