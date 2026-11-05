#ifndef XG1_FOLLOWCAMERA_DRAFT_H
#define XG1_FOLLOWCAMERA_DRAFT_H

#include "io.h"
#include "raceviewport.h"

/** @ghidraAddress USA: 0x8009567c */
extern s32 g_nSplitScreenLayout;
/** @ghidraAddress USA: 0x80106dd8 */
extern const u8 g_abCameraViewportKinds[7][4];

/** @ghidraAddress USA: 0x80177248 */
extern OSContPad g_adRacerControlInputs[4];
/** @ghidraAddress USA: 0x800956ec */
extern RacerPhysicsInputMapping g_adRacerInputMappings[4];

/** @ghidraAddress USA: 0x800a2244 */
void InterpolateTrackFogAtCamera(RaceViewportCameraCandidate *camera);

enum {
    CAMERA_LABEL_MAXIMUM_OPACITY = 192,
    CAMERA_LABEL_OPACITY_STEP = 16,
    CAMERA_LABEL_VISIBLE_TICK_LIMIT = 150,
    CAMERA_LABEL_HIDDEN_TICK_LIMIT = 300,
    CAMERA_RECOVERY_PORTAL_MODE = 10,
    CAMERA_FIRST_PERSON_MODE = 1,
    CAMERA_MOVEMENT_PROBE_RADIUS = 50,
    CAMERA_CHASE_MODE = 0,
    CAMERA_ALTERNATE_CHASE_MODE = 2,
    CAMERA_EXTENDED_CHASE_MODE = 3,
    CAMERA_VIEWPORT_FULL = 0,
    CAMERA_VIEWPORT_HORIZONTAL_HALF = 1,
    CAMERA_VIEWPORT_VERTICAL_HALF = 2,
    CAMERA_VIEWPORT_QUARTER = 3,
    CAMERA_MISSING_PATH_NODE = -1,
    CAMERA_MISSING_BRANCH_ATTRIBUTE = -1,
    RACER_MISSING_BRANCH_ATTRIBUTE = -2
};

/** @ghidraAddress USA: 0x8009bb58 */
#define CAMERA_BOOST_FIELD_OF_VIEW_RAMP_STEP 0.02
/** @ghidraAddress USA: 0x8009bb08 */
#define FIRST_PERSON_CAMERA_UP_RESPONSE 0.7
/** @ghidraAddress USA: 0x8009bb10 */
#define FIRST_PERSON_CAMERA_EYE_HEIGHT 60.0f
/** @ghidraAddress USA: 0x8009bb14 */
#define FIRST_PERSON_CAMERA_TARGET_HEIGHT 50.0f
/** @ghidraAddress USA: 0x8009bb18 */
#define FIRST_PERSON_CAMERA_STATIONARY_EYE_DAMPING 0.6
/** @ghidraAddress USA: 0x8009bb20 */
#define FIRST_PERSON_CAMERA_EYE_CONTACT_DAMPING 0.6
/** @ghidraAddress USA: 0x8009bb28 */
#define FIRST_PERSON_CAMERA_STATIONARY_TARGET_DAMPING 0.7
/** @ghidraAddress USA: 0x8009bb30 */
#define FIRST_PERSON_CAMERA_TARGET_CONTACT_DAMPING 0.7
/** @ghidraAddress USA: 0x8009bb38 */
#define RECOVERY_CAMERA_HEIGHT 200.0f
/** @ghidraAddress USA: 0x8009bb3c */
#define RECOVERY_CAMERA_RESPONSE 0.125f
/** @ghidraAddress USA: 0x8009bb40 */
#define RECOVERY_CAMERA_EYE_STEP_LIMIT 14.0f
/** @ghidraAddress USA: 0x8009bb44 */
#define RECOVERY_CAMERA_EYE_MINIMUM_DIVISOR 1.0f
/** @ghidraAddress USA: 0x8009bb48 */
#define RECOVERY_CAMERA_EYE_DIVISOR_SCALE (1.0f / RECOVERY_CAMERA_EYE_STEP_LIMIT)
/** @ghidraAddress USA: 0x8009bb4c */
#define RECOVERY_CAMERA_TARGET_STEP_LIMIT 14.0f
/** @ghidraAddress USA: 0x8009bb50 */
#define RECOVERY_CAMERA_TARGET_MINIMUM_DIVISOR 1.0f
/** @ghidraAddress USA: 0x8009bb54 */
#define RECOVERY_CAMERA_TARGET_DIVISOR_SCALE (1.0f / RECOVERY_CAMERA_TARGET_STEP_LIMIT)
/** @ghidraAddress USA: 0x8009ba24 */
#define EXTENDED_CHASE_CAMERA_DISTANCE_SCALE 1.2f
/** @ghidraAddress USA: 0x8009ba28 */
#define EXTENDED_CHASE_CAMERA_HEIGHT_SCALE 20.0f
/** @ghidraAddress USA: 0x8009ba2c */
#define CHASE_CAMERA_UNIT_SCALE 1.0f
/** @ghidraAddress USA: 0x8009ba30 */
#define CHASE_CAMERA_GRAVITY_SCALE 10.0f
/** @ghidraAddress USA: 0x8009ba38 */
#define CHASE_CAMERA_UP_RESPONSE 0.1
/** @ghidraAddress USA: 0x8009ba40 */
#define CHASE_CAMERA_TARGET_HEIGHT 70.0f
/** @ghidraAddress USA: 0x8009ba44 */
#define CHASE_CAMERA_TARGET_CHASSIS_FRACTION 0.5f
/** @ghidraAddress USA: 0x8009ba48 */
#define CHASE_CAMERA_TARGET_ROLL_SCALE 8.0f
/** @ghidraAddress USA: 0x8009ba50 */
#define CHASE_CAMERA_MINIMUM_FORWARD_PROJECTION 0.3
/** @ghidraAddress USA: 0x8009ba58 */
#define CHASE_CAMERA_FULL_HEIGHT 5.0f
/** @ghidraAddress USA: 0x8009ba5c */
#define CHASE_CAMERA_FULL_DISTANCE 300.0f
/** @ghidraAddress USA: 0x8009ba60 */
#define CHASE_CAMERA_HORIZONTAL_RACE_HEIGHT 5.0f
/** @ghidraAddress USA: 0x8009ba64 */
#define CHASE_CAMERA_HORIZONTAL_RACE_DISTANCE 600.0f
/** @ghidraAddress USA: 0x8009ba68 */
#define CHASE_CAMERA_VERTICAL_RACE_HEIGHT 5.0f
/** @ghidraAddress USA: 0x8009ba6c */
#define CHASE_CAMERA_VERTICAL_RACE_DISTANCE 500.0f
/** @ghidraAddress USA: 0x8009ba70 */
#define CHASE_CAMERA_VERTICAL_MENU_HEIGHT 5.0f
/** @ghidraAddress USA: 0x8009ba74 */
#define CHASE_CAMERA_VERTICAL_MENU_DISTANCE 300.0f
/** @ghidraAddress USA: 0x8009ba78 */
#define CHASE_CAMERA_QUARTER_RACE_HEIGHT 5.0f
/** @ghidraAddress USA: 0x8009ba7c */
#define CHASE_CAMERA_QUARTER_RACE_DISTANCE 500.0f
/** @ghidraAddress USA: 0x8009ba80 */
#define CHASE_CAMERA_HALF_MENU_HEIGHT 5.0f
/** @ghidraAddress USA: 0x8009ba84 */
#define CHASE_CAMERA_HALF_MENU_DISTANCE 400.0f
/** @ghidraAddress USA: 0x8009ba88 */
#define CHASE_CAMERA_RACE_SPRING 0.043
/** @ghidraAddress USA: 0x8009ba90 */
#define CHASE_CAMERA_MENU_SPRING 0.443
/** @ghidraAddress USA: 0x8009ba98 */
#define CHASE_CAMERA_VELOCITY_DAMPING 0.8
/** @ghidraAddress USA: 0x8009baa0 */
#define CHASE_CAMERA_VELOCITY_FOLLOW_SCALE 0.85
/** @ghidraAddress USA: 0x8009baa8 */
#define CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE 0.44
/** @ghidraAddress USA: 0x8009bab0 */
#define CHASE_CAMERA_MINIMUM_DISTANCE 200.0f
/** @ghidraAddress USA: 0x8009bab4 */
#define CHASE_CAMERA_COLLISION_RANGE 900.0f
/** @ghidraAddress USA: 0x8009bab8 */
#define CHASE_CAMERA_MAXIMUM_CORRECTION 100.0f
/** @ghidraAddress USA: 0x8009babc */
#define ALTERNATE_CHASE_CAMERA_GRAVITY_SCALE 10.0f
/** @ghidraAddress USA: 0x8009bac0 */
#define ALTERNATE_CHASE_CAMERA_UP_RESPONSE 0.1
/** @ghidraAddress USA: 0x8009bac8 */
#define ALTERNATE_CHASE_CAMERA_TARGET_HEIGHT 70.0f
/** @ghidraAddress USA: 0x8009bacc */
#define ALTERNATE_CHASE_CAMERA_TARGET_CHASSIS_FRACTION 0.5f
/** @ghidraAddress USA: 0x8009bad0 */
#define ALTERNATE_CHASE_CAMERA_TARGET_ROLL_SCALE 8.0f
/** @ghidraAddress USA: 0x8009bad8 */
#define ALTERNATE_CHASE_CAMERA_MINIMUM_FORWARD_PROJECTION 0.3
/** @ghidraAddress USA: 0x8009bae0 */
#define ALTERNATE_CHASE_CAMERA_SPRING 0.023
/** @ghidraAddress USA: 0x8009bae8 */
#define ALTERNATE_CHASE_CAMERA_VELOCITY_DAMPING 0.8
/** @ghidraAddress USA: 0x8009baf0 */
#define ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_SCALE 0.75
/** @ghidraAddress USA: 0x8009baf8 */
#define ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE 0.44
/** @ghidraAddress USA: 0x8009bb00 */
#define ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE 200.0f

#endif
