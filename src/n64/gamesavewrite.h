#ifndef XG1_GAMESAVEWRITE_H
#define XG1_GAMESAVEWRITE_H

#include "gamesave.h"
#include "gamesavestate.h"
#include "menu.h"

/** @ghidraAddress USA: 0x800666b4 */
void SerializeDriverSaveRecord(u8 **destination, u32 *size, DriverSaveProfileCandidate *profile);

#endif
