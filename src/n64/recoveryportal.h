#ifndef XG1_N64_RECOVERYPORTAL_H
#define XG1_N64_RECOVERYPORTAL_H

#include "camera.h"
#include "portal.h"

/** Incomplete racer-portal view of a combat pool slot with a 0x270-byte stride. */
typedef struct RacerPortalEndpointPrefix RacerPortalEndpointPrefix;

/**
 * Portal-specific view through the render callback; allocation and strides require full slots.
 * Bytes 0x238..0x247 have no proven declaration. The range is not inferred alignment padding.
 */
struct RacerPortalEndpointPrefix {
    PortalTransitState transit;    /*!< Common path, membrane, and transfer state at offset zero. */
    u8 unrecoveredPoolStorage[16]; /*!< Unfinished pool declarations at 0x238..0x247. */
    f32 position[3];               /*!< World position for visibility and spatial sound. */
    Gfx *displayListStart;         /*!< Alternate-list cursor, cleared by pool allocation. */
    u16 flags;                     /*!< Pool rendering flags, cleared by allocation. */
    s16 poolKind;                  /*!< Effect code supplied to AllocateCombatEffectSlot. */
    void *next;                    /*!< Active or free combat-list successor. */
    void (*update)(RacerPortalEndpointPrefix *, void *); /*!< Combat-list update callback. */
    void (*render)(RacerCameraState *, RacerPortalEndpointPrefix *, s32); /*!< Render callback. */
};

/** Recovery endpoint kinds, path selection, prediction, and timeout constants. */
enum {
    RECOVERY_PORTAL_REQUIRED_SLOTS = 2,   /*!< Both endpoints need a free combat slot. */
    RECOVERY_PORTAL_EXIT_POOL_KIND = 31,  /*!< Combat effect code for the track exit. */
    RECOVERY_PORTAL_ENTRY_POOL_KIND = 32, /*!< Combat effect code for the airborne entrance. */
    RECOVERY_PORTAL_PATH_ANCHOR = 2,   /*!< Branch-attribute bit selecting a recovery exit node. */
    RECOVERY_PORTAL_MISSING_NODE = -1, /*!< No path node or pending transition. */
    RECOVERY_PORTAL_EXIT_TICKS = 300,  /*!< Initial recovery-exit countdown. */
    RECOVERY_PORTAL_PREDICTION_STEPS = 40 /*!< Discrete position and gravity integration steps. */
};

/** Initial predicted entrance time stored in the first path side-offset slot. */
#define RECOVERY_PORTAL_INITIAL_PREDICTION 40.0f
/** Width scale of the predicted airborne entrance. */
#define RECOVERY_PORTAL_ENTRY_WIDTH 4.0f

/** Free combat slots, decremented by allocation. @ghidraAddress USA: 0x8017f558 */
extern s32 g_nFreeCombatEffectSlots;
/** Two shared recovery membrane vertex banks. @ghidraAddress USA: 0x801833a0 */
extern Vtx *g_apRecoveryPortalMembraneVertices[2];

/**
 * Create a track exit and a predicted entrance for racer recovery.
 * Fewer than two free slots requests recovery again. Allocation failure returns
 * without rollback; a successfully allocated first endpoint remains partially initialised.
 * @param racer Complete writable racer with valid active path sample, lighting, and gravity.
 * @pre Track nodes and shared membrane banks are available. A pending transition can traverse
 * a valid successor chain to a recovery anchor. The selected exit has two valid successor nodes.
 * @ghidraAddress USA: 0x800d5298
 */
void CreateRacerRecoveryPortalPair(struct RacerPhysicsStateCandidate *racer);

/**
 * Pop and activate one combat slot without clearing its effect-specific storage.
 * @param kind Effect code stored as a signed halfword in the allocated slot.
 * @return Slot pointer, or null when the free list is empty.
 * @ghidraAddress USA: 0x800b4afc
 */
void *AllocateCombatEffectSlot(s32 kind);

/**
 * Resolve a successor using the current and following node link encodings.
 * @param nodes Readable path-node table with a following record when the current link permits it.
 * @param node Current valid node index.
 * @return Successor index, or -1 when the current link is the terminal sentinel.
 * @ghidraAddress USA: 0x800a5484
 */
s32 GetNextTrackPathNode(TrackPathNodeCandidate *nodes, s32 node);

/**
 * Update racer endpoint prediction and then advance common portal transit.
 * Recovery sources outside the closing phase use path.sampleSideOffsets[0] as a prediction clock.
 * A nonnegative clock starts at the owner's first chassis endpoint and velocity, advancing
 * position by velocity and then velocity by gravity once per integer step strictly below the
 * clock. Fractional positive clocks round the iteration count upwards. Copy the result into the
 * first sampled path position and endpoint world position, then subtract one from the clock,
 * including when its initial value is zero. Negative or unordered clocks copy the owner's current
 * world position to both destinations without changing the clock. Closing recovery sources skip
 * prediction. Dormant endpoints of every kind then replace only the visible world position with
 * their owner's active path sample. Always call common transit using the captured paired pointer.
 * @param endpoint Writable existing racer portal; untouched fields retain their values until
 * the common transit callback updates them. Its first path sample doubles as a predicted centre.
 * @param previous Previous active combat-list slot; unused by the endpoint callback.
 * @pre Owner is valid for recovery tracking or dormant anchoring, and its selected path sample is
 * zero or one. A nonnegative prediction clock is finite and permits a terminating loop with a
 * representable signed step counter. Endpoint and owner storage are disjoint. Common transit's
 * storage and runtime requirements apply, including any required paired endpoint.
 * @ghidraAddress USA: 0x800d5904
 */
void UpdateRacerPortalEndpoint(RacerPortalEndpointPrefix *endpoint, void *previous);

/**
 * Record the alternate display-list cursor and draw an active portal membrane.
 * @param camera Readable camera for RenderPortalMembrane.
 * @param endpoint Writable portal with initialised transit state.
 * @param bufferIndex Reflection, vertex, and matrix bank index, zero or one.
 * @ghidraAddress USA: 0x800d68c4
 */
void RenderRacerPortalEndpoint(RacerCameraState *camera,
                               RacerPortalEndpointPrefix *endpoint,
                               s32 bufferIndex);

#endif
