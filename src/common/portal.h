#ifndef XG1_PORTAL_H
#define XG1_PORTAL_H

#include "ultratypes.h"

typedef struct PortalTransitState {
    u8 unknown[528]; /* +0x00 */
    struct PortalTransitState *paired;
    u8 unknownTail[36]; /* +0x214: storage ends with the enclosing endpoint. */
} PortalTransitState;

typedef struct {
    u8 unknown[16]; /* +0x00 */
    f32 position[3];
    u8 unknown1C[12]; /* +0x1C */
    PortalTransitState transit;
} TrackPortalEndpoint;

/** @ghidraAddress USA: 0x800d5b00 */
void UpdatePortalTransitState(PortalTransitState *state,
                              PortalTransitState *paired,
                              f32 position[3]);

/** @ghidraAddress USA: 0x800d58d8 */
void UpdateTrackPortalEndpoint(TrackPortalEndpoint *object, void *previous);

#endif
