#ifndef XG1_N64_RACEINTERFACE_H
#define XG1_N64_RACEINTERFACE_H

/**
 * @file
 * Race interface text, cheats, and the Controller Pak status poll.
 */

#include "common/libultra/include/ultratypes.h"

/** Localisation identifiers for pause, HUD, and progression messages in resource seven. */
enum {
    RACE_INTERFACE_GREAT_LAP_TEXT = 117,        /*!< Lap-record notification. */
    RACE_INTERFACE_NO_TEXT = 123,               /*!< Negative confirmation button. */
    RACE_INTERFACE_PAUSED_TEXT = 143,           /*!< Pause panel heading. */
    RACE_INTERFACE_QUIT_QUESTION_TEXT = 144,    /*!< Quit confirmation question. */
    RACE_INTERFACE_RESTART_QUESTION_TEXT = 145, /*!< Restart confirmation question. */
    RACE_INTERFACE_GAME_OVER_TEXT = 146,        /*!< End-of-race heading. */
    RACE_INTERFACE_ORDINAL_TEXT_BASE = 146,     /*!< Add a placement from one through eight. */
    RACE_INTERFACE_FINAL_RACE_TEXT = 155,       /*!< Last progression stage without a target. */
    RACE_INTERFACE_QUALIFY_TEXT = 156, /*!< Percent-one substitution for required placement. */
    RACE_INTERFACE_QUIT_TEXT = 157,    /*!< Quit menu item. */
    RACE_INTERFACE_RESTART_TEXT = 166, /*!< Restart menu item. */
    RACE_INTERFACE_RESUME_TEXT = 194,  /*!< Resume menu item. */
    RACE_INTERFACE_YES_TEXT = 209,     /*!< Affirmative confirmation button. */
    RACE_INTERFACE_MAXIMUM_PLACE = 8   /*!< Lowest placement used for qualification text. */
};

/**
 * Localised wide GAME OVER heading read by the centred end-of-race overlay.
 * Preparation copies resource-seven string 146 and its terminator. Complete destination
 * capacity remains unverified; this unsized declaration does not establish an allocation.
 * @ghidraAddress USA: 0x80175578
 */
extern u16 g_awRaceGameOverText[];

/**
 * Begin an accessory-status polling session unless its menu screen is already present.
 * The new session retains current focus, sets success to one and operation state to two,
 * clears completion and request-stack state, and inserts the polling screen.
 * @param context Unused compatibility argument; not retained or dereferenced.
 * @param completed Optional callback invoked after session completion with the UI update
 * context and integer session result. The callback result is ignored.
 * @pre Menu and Controller Pak worker services and their shared session state are initialised.
 * A nonnull callback remains executable through the asynchronous session.
 * @ghidraAddress USA: 0x80071010
 */
void BeginControllerPakStatusPoll(void *context, void (*completed)(void *context, s32 result));

/**
 * Prepare pause/HUD text, qualification instructions, and demo or interactive race entry.
 * Clear menu focus before changing runtime feature flags. Demo preparation enables the race
 * settings override and clears active flags; interactive preparation disables the override
 * and copies saved flags. Copy ten localised strings in fixed order, then clear qualification
 * text. Exactly one configured local player in progression modes six through eight permits
 * qualification text. A negative next-stage track selects Final Race; otherwise subtract
 * entrant-zero points from the current target and map the deficit to required placement.
 * Seven or more points require first place, six require second, through one requiring seventh;
 * nonpositive deficits select eighth. Resolve the qualification format before its ordinal.
 * Always load name-cheat artwork afterwards. Demo preparation starts exit presentation only
 * from idle; interactive preparation queues accessory polling with the race-entry callback.
 * @param demo Nonzero selects demo preparation; zero selects interactive preparation.
 * @pre Localisation and menu services are initialised. Destination buffers have room for each
 * translated string and terminator. A qualifying progression stage and its following record
 * are readable, and entrant zero is valid. Target-minus-points fits a signed 32-bit integer.
 * Shared callbacks may change configuration; reads occur in the original service order.
 * @ghidraAddress USA: 0x8005bdd0
 */
void PrepareRaceInterfaceTextAndCheats(s32 demo);

#endif
