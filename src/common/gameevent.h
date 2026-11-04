#ifndef XG1_GAMEEVENT_H
#define XG1_GAMEEVENT_H

#include "os.h"

typedef struct {
    s32 type;
} GameEventMessageHeader;

enum { GAME_EVENT_CONTROLLER_READ_REQUEST = 24 };

/** @ghidraAddress USA: 0x801688b0 */
extern OSMesgQueue g_adSerialEventQueue;

/** @ghidraAddress USA: 0x80169c90 */
extern OSMesgQueue g_adGameEventQueue;

/** @ghidraAddress USA: 0x8004ddfc */
void RunSerialEventRelayThread(void *argument);

#endif
