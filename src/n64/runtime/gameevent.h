#ifndef XG1_GAMEEVENT_H
#define XG1_GAMEEVENT_H

/**
 * @file
 * Message types exchanged between the scheduler, the worker threads, and the interrupt events,
 * with the game event queues and the serial event relay.
 */

#include "os.h"

/** Message layout that every game event points to; the receiver reads only the type. */
typedef struct {
    s32 type; /*!< Event type, one of the GAME_EVENT values. */
} GameEventMessageHeader;

/** Types of the game event messages. */
enum {
    GAME_EVENT_CONTROLLER_READ_FINISHED = 1,   /*!< Serial interface finished a controller read. */
    GAME_EVENT_RETRACE = 2,                    /*!< Vertical retrace. */
    GAME_EVENT_SP_COMPLETE = 3,                /*!< RSP task completed or yielded. */
    GAME_EVENT_DP_COMPLETE = 4,                /*!< RDP finished a frame. */
    GAME_EVENT_GRAPHICS_FRAME_AVAILABLE = 7,   /*!< A frame buffer can be built again. */
    GAME_EVENT_PRE_NMI = 8,                    /*!< Reset button pressed before the NMI. */
    GAME_EVENT_RENDER_COMPLETE = 9,            /*!< A worker finished rendering. */
    GAME_EVENT_RACE_UPDATE_COMPLETE = 10,      /*!< The race worker finished an update. */
    GAME_EVENT_RACE_INITIALIZED = 11,          /*!< The race worker initialised a session. */
    GAME_EVENT_MENU_UPDATE_COMPLETE = 12,      /*!< The menu worker finished an update. */
    GAME_EVENT_MENU_INITIALIZED = 13,          /*!< The menu worker finished initialisation. */
    GAME_EVENT_INITIALIZE_RACE = 14,           /*!< Request to initialise the race worker. */
    GAME_EVENT_RACE_NEEDS_INITIALIZATION = 15, /*!< Mark the race worker for initialisation. */
    GAME_EVENT_RESUME_RACE = 16,               /*!< Let the initialised race worker update. */
    GAME_EVENT_RACE_EXIT_REQUESTED = 17,       /*!< The race requested its end. */
    GAME_EVENT_MENU_NEEDS_INITIALIZATION = 18, /*!< Mark the menu worker for initialisation. */
    GAME_EVENT_INITIALIZE_SESSION = 19,        /*!< Command a worker to initialise its session. */
    GAME_EVENT_UPDATE = 20,                    /*!< Command a worker to update one frame. */
    GAME_EVENT_UPDATE_RACE_AND_MARK_ACTIVE = 22, /*!< Race update that marks simulation active. */
    GAME_EVENT_RENDER = 23,                      /*!< Command a worker to render a frame. */
    GAME_EVENT_CONTROLLER_READ_REQUEST = 24,     /*!< Start a controller read on the relay. */
    GAME_EVENT_SCREENSHOT_COMPLETE = 25,         /*!< The race worker exported a screenshot. */
    GAME_EVENT_EXPORT_SCREENSHOT = 26,           /*!< Command a screenshot export. */
    GAME_EVENT_CONTROLLER_INPUT_READY = 27,      /*!< New controller input for the menu worker. */
    GAME_EVENT_CONTROLLER_BUS_AVAILABLE = 28     /*!< The Pak worker released the controller bus. */
};

/**
 * Queue of serial interface events and controller read requests, drained by the relay thread.
 *
 * @ghidraAddress USA: 0x801688b0
 */
extern OSMesgQueue g_adSerialEventQueue;

/**
 * Main event queue of the scheduler, receiving interrupt events and worker replies.
 *
 * @ghidraAddress USA: 0x80169c90
 */
extern OSMesgQueue g_adGameEventQueue;

/**
 * Relay serial events to the game event queue forever. A controller read request instead
 * starts a controller read.
 *
 * @param argument Unused by the routine.
 * @ghidraAddress USA: 0x8004ddfc
 */
void RunSerialEventRelayThread(void *argument);

#endif
