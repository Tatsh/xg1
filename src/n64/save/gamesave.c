#include "n64/save/gamesave.h"

u32 GetSerializedGameSaveSize(void) {
    return SerializeGameSaveSnapshot(0);
}

s32 ExportGameSaveSnapshot(u8 *destination) {
    SerializeGameSaveSnapshot(destination);
    return 1;
}
