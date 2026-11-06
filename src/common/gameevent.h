#ifndef XG1_GAMEEVENT_H
#define XG1_GAMEEVENT_H

#include "os.h"

typedef struct {
    s32 type;
} GameEventMessageHeader;

enum {
    GAME_EVENT_RENDER_COMPLETE = 9,
    GAME_EVENT_RACE_UPDATE_COMPLETE = 10,
    GAME_EVENT_RACE_INITIALIZED = 11,
    GAME_EVENT_RACE_EXIT_REQUESTED = 17,
    GAME_EVENT_INITIALIZE_SESSION = 19,
    GAME_EVENT_UPDATE = 20,
    GAME_EVENT_UPDATE_RACE_AND_MARK_ACTIVE = 22,
    GAME_EVENT_RENDER = 23,
    GAME_EVENT_CONTROLLER_READ_REQUEST = 24,
    GAME_EVENT_SCREENSHOT_COMPLETE = 25,
    GAME_EVENT_EXPORT_SCREENSHOT = 26
};

/** @ghidraAddress USA: 0x801688b0 */
extern OSMesgQueue g_adSerialEventQueue;

/** @ghidraAddress USA: 0x80169c90 */
extern OSMesgQueue g_adGameEventQueue;

/** @ghidraAddress USA: 0x8004ddfc */
void RunSerialEventRelayThread(void *argument);

#endif
