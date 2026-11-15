#ifndef XG1_RACEINIT_DRAFT_H
#define XG1_RACEINIT_DRAFT_H

#include "chaseformation.h"
#include "gamescheduler.h"
#include "lensflare.h"
#include "memfill.h"
#include "raceconfiguration.h"
#include "raceprogressstrip.h"
#include "scorepickup.h"

enum {
    RACE_SESSION_FIRST_NON_RACING_TRACK = 13,
    RACE_SESSION_CHASE_RACER_CAPACITY = 8,
    RACE_SESSION_RACER_CAPACITY = 10,
    RACE_SESSION_AI_PARAMETER_OFFSET = 10,
    RACE_SESSION_CHASE_PARAMETER_INDEX = 17,
    RACE_SESSION_MARKER_COLOR_COUNT = 7,
    RACE_SESSION_MARKERS_DISABLED = 0x1000,
    RACE_SESSION_MARKER_SCENE_KIND = 9,
    RACE_SESSION_MARKER_TEXTURE = 6,
    RACE_SESSION_DEMO_TWO_VIEW_PERIOD = 3,
    RACE_SESSION_DEMO_FOUR_VIEW_PERIOD = 6
};

/** Initial follow-camera settings observed in the USA ROM. */
enum {
    RACER_CAMERA_INITIAL_FAR_CLIP = 6000,    /*!< World-unit far clipping distance. */
    RACER_CAMERA_INITIAL_FOG_START = 920,    /*!< Fog onset distance. */
    RACER_CAMERA_INITIAL_FOG_PLANE = 1,      /*!< Initial fog plane selection. */
    RACER_CAMERA_INITIAL_TURN_OPACITY = 255, /*!< Fully visible turn indicator. */
    RACER_CAMERA_NO_TRACKED_FLASH = -1,      /*!< No tracked intermittent flash. */
    RACER_CAMERA_RESET_FOLLOW = 1 /*!< Rebuild the follow-camera state on first update. */
};

/** Initial camera eye X coordinate. @ghidraAddress USA: 0x8004ba54 */
extern const f32 g_flInitialRacerCameraEyeX;
/** Initial camera eye Y coordinate. @ghidraAddress USA: 0x8004ba58 */
extern const f32 g_flInitialRacerCameraEyeY;
/** Initial camera eye Z coordinate. @ghidraAddress USA: 0x8004ba5c */
extern const f32 g_flInitialRacerCameraEyeZ;
/** Initial camera target Y coordinate. @ghidraAddress USA: 0x8004ba60 */
extern const f32 g_flInitialRacerCameraTargetY;
/** Initial camera target Z coordinate. @ghidraAddress USA: 0x8004ba64 */
extern const f32 g_flInitialRacerCameraTargetZ;
/** Initial camera up-vector Y component. @ghidraAddress USA: 0x8004ba68 */
extern const f32 g_flInitialRacerCameraUpY;
/** Large initial squared distance so no flash is selected. @ghidraAddress USA: 0x8004ba6c */
extern const f32 g_flInitialRacerCameraFlashDistanceSquared;
/** Initial path forward-vector Z component. @ghidraAddress USA: 0x8004ba70 */
extern const f32 g_flInitialRacerCameraPathForwardZ;
/** Initial path lateral-vector X component. @ghidraAddress USA: 0x8004ba74 */
extern const f32 g_flInitialRacerCameraPathLateralX;

/** Signed three-component placement extent or direction, interpreted by the scene kind. */
typedef struct {
    s16 values[3]; /*!< Signed XYZ components, with kind-specific scale or direction meaning. */
} RaceMarkerExtentCandidate;

/** Integer world-space placement position. */
typedef struct {
    s32 values[3]; /*!< XYZ world coordinates converted separately to float by constructors. */
} RaceMarkerPositionCandidate;

/** Complete 32-byte placement view with unread serialised ranges still unfinished. */
typedef struct {
    u8 kind;    /*!< Scene dispatcher tag selecting the constructor. */
    u8 subtype; /*!< Kind-specific variant; selects scrolling-effect geometry and colours. */
    RaceMarkerExtentCandidate extent;     /*!< Kind-specific extent or direction vector. */
    RaceMarkerPositionCandidate position; /*!< Initial world-space origin. */
    s32 sizeFixed16; /*!< Signed horizontal 16.16 size for kind one; unread by billboard kind nine.
                      */
    u8 texture;      /*!< Kind-specific texture or procedural-style selector. */
    u8 color[3];     /*!< Primitive RGB or particle target colour, according to scene kind. */
    u8 unrecovered1c[4]; /*!< Unread serialised tail, not established alignment padding. */
} RaceMarkerSceneRecordCandidate;

typedef struct {
    RacerNeighborResponseCandidate neighbor;
    f32 trackImpactDamage;
} RaceSessionDifficultyParametersCandidate;

/* Only reset writes have been identified for these three contiguous words. */
/** @ghidraAddress USA: 0x801712d0 */
extern s32 g_anUnrecoveredRaceResetWords[3];
/** @ghidraAddress USA: 0x8016f210 */
extern s32 g_anUnrecoveredRaceResetState[2];
/** @ghidraAddress USA: 0x8016f218 */
extern f32 g_flUnrecoveredRaceResetState;
/** @ghidraAddress USA: 0x8016aa58 */
extern s32 g_nUnrecoveredRaceSessionState;
/** @ghidraAddress USA: 0x8004bb04 */
extern const f32 g_flInitialUnrecoveredRaceResetState;
/** @ghidraAddress USA: 0x801689a0 */
extern RacerPhysicsModelCandidate *g_adRaceSessionModelCache[RACER_MODEL_ASSET_COUNT];
/** @ghidraAddress USA: 0x8009562c */
extern RacerPhysicsVehicleParametersCandidate *g_adRaceVehicleParameters[RACER_MODEL_ASSET_COUNT];
/** @ghidraAddress USA: 0x80095ab0 */
extern f32 g_adRaceAiBoostStrengths[];
/** @ghidraAddress USA: 0x8004b698 */
extern RomAssetDescriptor g_adRaceHudAssetDescriptors[1];
/** @ghidraAddress USA: 0x80095794 */
extern RaceSessionDifficultyParametersCandidate g_adRaceDifficultyParameters[];
/** @ghidraAddress USA: 0x8004bae4 */
extern const RaceMarkerExtentCandidate g_adRaceMarkerExtents[1];
/** @ghidraAddress USA: 0x80095ad8 */
extern const u8 g_abRaceMarkerRed[];
/** @ghidraAddress USA: 0x80095ae0 */
extern const u8 g_abRaceMarkerGreen[];
/** @ghidraAddress USA: 0x80095ae8 */
extern const u8 g_abRaceMarkerBlue[];

/** @ghidraAddress USA: 0x8004e1f0 */
void ResetIndexedObjectPointerCache(void);
/** Allocate a scene-list sentinel and dispatch the supplied tagged object stream.
 * Allocation failure clears the root pointer without resetting the frame counter.
 * Successful allocation resets the counter and initialises only the sentinel callbacks,
 * successor, deferred list, and flags. A null stream returns before pool initialisation.
 * A nonnull stream prepares membrane/heat pools and, in solo-score mode, reusable pickups.
 * Constructors return byte advances; their allocation failures do not stop dispatch.
 * Tag four repeats without advancing. An unhandled tag terminates dispatch, followed by
 * initialisation of horizontal drift, combat effects, racer shots, and reusable flares.
 * @param stream Readable tagged records, or null to create only the sentinel.
 * @pre Nonnull streams eventually terminate with an unhandled tag and each consumed record
 * meets its constructor's requirements. Tag four and zero constructor advances stall.
 * Shared resources and the main arena are initialised. The sentinel allocation is forty
 * bytes; its inherited scene word and final word remain unfinished and are not padding.
 * @ghidraAddress USA: 0x8009f310
 */
void LoadSceneObjectStream(const void *stream);
/** Initialise the racer view, fog, label state, and track-path probe.
 * The eye starts at the ROM camera origin; the target and world-up vector
 * retain their separately stored initial values. Attach the camera to the
 * racer, clear all eight label slots, find the nearest path node, resolve
 * path branches, then perform the first follow-camera update.
 * @param camera Writable complete 0x1f0-byte race camera.
 * @param racer Writable racer whose camera back-pointer is set.
 * @pre Track path data and racer state are ready; path resolution may read
 * the supplied initial eye position and writes the local up-vector scratch.
 * @ghidraAddress USA: 0x8004eca0
 */
void InitializeRacerCamera(RaceViewportCameraCandidate *camera, RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x8004e47c */
void ConfigureSplitScreenViewports(void);
/** Allocate and initialise a camera-facing textured scene billboard.
 * Convert the record position to float, set its size from the signed extent length,
 * select one of three texture images, and copy RGB with opaque alpha.
 * @param record Readable complete 32-byte scene placement.
 * @return Always SCENE_BILLBOARD_RECORD_BYTES, including allocation failure.
 * @pre The scene allocator is ready and the extent-square sum fits signed 32 bits.
 * @stub Register choices and a few instruction placements remain unmatched.
 * @ghidraAddress USA: 0x801018b8
 */
s32 LoadCameraFacingSceneBillboard(const RaceMarkerSceneRecordCandidate *record);
/** Reset continuous sound slots for up to four active collision racers.
 * Local racers receive their own listener index and enabled engine sound;
 * other racers receive listener zero and disabled engine sound. Each slot's
 * engine and wind request flags are cleared.
 * @pre Collision racer limit and viewport count are initialised. Sound arrays
 * have at least four entries and are not concurrently updated.
 * @ghidraAddress USA: 0x8005b30c
 */
void InitializeRacerContinuousSoundSlots(void);

#endif
