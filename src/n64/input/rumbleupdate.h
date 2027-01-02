#ifndef XG1_N64_RUMBLEUPDATE_H
#define XG1_N64_RUMBLEUPDATE_H

/**
 * @file
 * Rumble Pak requests, controller accessory records, and the state of the per-frame rumble
 * update.
 */

#include "common/random.h"
#include "n64/frontend/menuworker.h"
#include "n64/libultra/include/motor.h"
#include "n64/pak/controllerpak.h"
#include "n64/pak/pakport.h"
#include "n64/runtime/raceworker.h"

/** Rumble suppression and recovery parameters. */
enum {
    RUMBLE_STOP_REPETITIONS = 3,   /*!< Consecutive stop attempts during each suppressed update. */
    RUMBLE_STATUS_POLL_LIMIT = 60, /*!< Retry failed motors at counter values of at least sixty. */
    RUMBLE_ACTIVE = 1, /*!< Stored motor-on indication, also set after identification. */
    RUMBLE_NEEDS_INITIALIZATION = 1, /*!< Stored request to identify the accessory again. */
    RUMBLE_SUPPRESSED = 1 /*!< Suppression value imposed by a nonzero blackout argument. */
};

/** SI completion queue temporarily installed during controller accessory transactions.
 * @ghidraAddress USA: 0x80169cb0
 */
extern OSMesgQueue g_adPakSerialEventQueue;
/** Queue to restore to the SI event after accessory transactions; may be null.
 * @ghidraAddress USA: 0x8015e9a8
 */
extern OSMesgQueue *g_pPakPreviousSerialEventQueue;
/** SI event identifier storage; its address is passed as the message value.
 * @ghidraAddress USA: 0x80175d48
 */
extern u32 g_dwSerialInterruptMessage;
/** Four complete PFS records shared by Controller Pak and Rumble Pak operations.
 * @ghidraAddress USA: 0x8016ed48
 */
extern OSPfs g_adControllerAccessoryPfs[CONTROLLER_PORT_COUNT];
/** Three adjacent per-controller request arrays, with a 48-byte N64 extent. */
typedef struct {
    s32 framesRemaining[CONTROLLER_PORT_COUNT]; /*!< Remaining effect updates for each port. */
    s32 randomActivationPeriod[CONTROLLER_PORT_COUNT]; /*!< Activation divisor. */
    s32 decayFrameThreshold[CONTROLLER_PORT_COUNT];    /*!< Decay threshold. */
} RumbleRequestState;

/** Shared view of the three contiguous, independently named rumble arrays.
 * @ghidraAddress USA: 0x8016ef18
 */
extern RumbleRequestState g_sRumbleRequestState;

/** Shared recovery counter; increments each call and resets when its new value exceeds sixty.
 * @ghidraAddress USA: 0x80097aa0
 */
extern s32 g_nRumbleControllerStatusPollCounter;
/** Suppression value from the end of the preceding update; zero permits initial identification.
 * @ghidraAddress USA: 0x80097aa8
 */
extern s32 g_nRumblePreviousSuppression;
/** Four controller status records refreshed at most once during a recovery update.
 * @ghidraAddress USA: 0x80186028
 */
extern OSContStatus g_adRumbleControllerQueryStatus[CONTROLLER_PORT_COUNT];

#endif
