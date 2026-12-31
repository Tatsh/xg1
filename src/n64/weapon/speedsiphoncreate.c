#include "n64/track/recoveryportal.h"
#include "n64/weapon/speedsiphon.h"
#include "n64/weapon/speedsiphonrender.h"

enum {
    SPEED_SIPHON_INITIAL_RENDER_FLAGS = 3,
    SPEED_SIPHON_INITIAL_LIFETIME_FRAMES = 1200,
    SPEED_SIPHON_INITIAL_GRACE_FRAMES = 16
};

typedef struct {
    f32 values[3];
} SpeedSiphonVector;

void CreateRacerSpeedSiphonBeam(WeaponUpdateRacerCandidate *racer) {
    RacerSpeedSiphonBeamPrefix *beam;

    beam = AllocateCombatEffectSlot(racer->nWeaponCode);
    if (beam != 0) {
        beam->update = UpdateRacerSpeedSiphonBeam;
        beam->render = RenderRacerSpeedSiphonBeam;
        beam->flags |= SPEED_SIPHON_INITIAL_RENDER_FLAGS;
        *(SpeedSiphonVector *)beam->origin = *(SpeedSiphonVector *)racer->chassisEndpoints[1];
        beam->racer = (RacerPhysicsStateCandidate *)racer;
        *(u32 *)beam->unrecoveredInitialControl = 0;
        beam->width = g_flSpeedSiphonInitialScale;
        beam->length = g_flSpeedSiphonInitialScale;
        *(u32 *)beam->unrecoveredSecondaryControl = 0;
        beam->remainingFrames = SPEED_SIPHON_INITIAL_LIFETIME_FRAMES;
        *(SpeedSiphonVector *)beam->direction = *(SpeedSiphonVector *)racer->weaponAimDirection;
        beam->firstTextureOffset = 0;
        beam->secondTextureOffset = 0;
        beam->acquisitionGraceFrames = SPEED_SIPHON_INITIAL_GRACE_FRAMES;
        beam->phase = SPEED_SIPHON_SEARCHING;
    }
}
