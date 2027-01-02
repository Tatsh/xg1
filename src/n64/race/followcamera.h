#ifndef XG1_N64_FOLLOWCAMERA_H
#define XG1_N64_FOLLOWCAMERA_H

/**
 * @file
 * Viewport kinds, racer controller input, and the tuning constants of the chase, first-person,
 * and recovery-portal cameras that follow each racer.
 */

#include "io.h"
#include "n64/graphics/raceviewportcamera.h"

/**
 * Viewport kind of each racer camera from the CAMERA_VIEWPORT constants, indexed by the
 * split-screen layout and then by the racer index.
 * @ghidraAddress USA: 0x80106dd8
 */
extern const u8 g_abCameraViewportKinds[7][4];

/**
 * Controller state of each local racer for the current simulation update. The scheduler copies
 * the pad of the controller assigned to each local player and clears the remaining entries, or
 * copies every controller port in order while the race worker awaits initialisation.
 * @ghidraAddress USA: 0x80177248
 */
extern OSContPad g_adRacerControlInputs[4];

/** Racer label fading, camera modes, viewport kinds, and path branch sentinels. */
enum {
    CAMERA_LABEL_MAXIMUM_OPACITY = 192,    /*!< Opacity of a fully faded-in racer label. */
    CAMERA_LABEL_OPACITY_STEP = 16,        /*!< Racer label opacity change per update. */
    CAMERA_LABEL_VISIBLE_TICK_LIMIT = 150, /*!< Visible updates before a racer label fades out. */
    CAMERA_LABEL_HIDDEN_TICK_LIMIT = 300,  /*!< Hidden updates before a racer label resets. */
    CAMERA_RECOVERY_PORTAL_MODE = 10,      /*!< Mode forced by the racer recovery portal flag. */
    CAMERA_FIRST_PERSON_MODE = 1,          /*!< Eye above the front chassis endpoint. */
    CAMERA_MOVEMENT_PROBE_RADIUS = 50,     /*!< Radius of the track movement probe of the eye. */
    CAMERA_CHASE_MODE = 0,                 /*!< Spring-driven eye behind and above the racer. */
    CAMERA_ALTERNATE_CHASE_MODE = 2,       /*!< Chase eye with the ALTERNATE_CHASE_CAMERA tuning. */
    CAMERA_EXTENDED_CHASE_MODE = 3,        /*!< Chase eye with a scaled distance and height. */
    CAMERA_VIEWPORT_FULL = 0,              /*!< Viewport covering the whole screen. */
    CAMERA_VIEWPORT_HORIZONTAL_HALF = 1,   /*!< Viewport of the horizontal half-screen kind. */
    CAMERA_VIEWPORT_VERTICAL_HALF = 2,     /*!< Viewport of the vertical half-screen kind. */
    CAMERA_VIEWPORT_QUARTER = 3,           /*!< Viewport covering a quarter of the screen. */
    CAMERA_MISSING_PATH_NODE = -1,         /*!< Path node index of an absent alternate branch. */
    CAMERA_MISSING_BRANCH_ATTRIBUTE = -1,  /*!< Camera branch attribute for an absent branch. */
    RACER_MISSING_BRANCH_ATTRIBUTE = -2    /*!< Racer branch attribute for an absent branch. */
};

/**
 * Largest rise per update of the field-of-view scale towards the boost strength of the racer.
 * @ghidraAddress USA: 0x8009bb58
 */
#define CAMERA_BOOST_FIELD_OF_VIEW_RAMP_STEP 0.02
/**
 * Fraction of the gap to the desired up vector closed per first-person update.
 * @ghidraAddress USA: 0x8009bb08
 */
#define FIRST_PERSON_CAMERA_UP_RESPONSE 0.7
/**
 * First-person eye height above the front chassis endpoint, along the desired up vector.
 * @ghidraAddress USA: 0x8009bb10
 */
#define FIRST_PERSON_CAMERA_EYE_HEIGHT 60.0f
/**
 * First-person target height above a point one chassis length ahead of the front chassis
 * endpoint.
 * @ghidraAddress USA: 0x8009bb14
 */
#define FIRST_PERSON_CAMERA_TARGET_HEIGHT 50.0f
/**
 * Fraction removed from the first-person eye step when both track contacts report a zero
 * surface correction.
 * @ghidraAddress USA: 0x8009bb18
 */
#define FIRST_PERSON_CAMERA_STATIONARY_EYE_DAMPING 0.6
/**
 * Fraction removed from the component of the first-person eye step along the summed surface
 * correction of the track contacts.
 * @ghidraAddress USA: 0x8009bb20
 */
#define FIRST_PERSON_CAMERA_EYE_CONTACT_DAMPING 0.6
/**
 * Fraction removed from the first-person target step when both track contacts report a zero
 * surface correction.
 * @ghidraAddress USA: 0x8009bb28
 */
#define FIRST_PERSON_CAMERA_STATIONARY_TARGET_DAMPING 0.7
/**
 * Fraction removed from the component of the first-person target step along the summed surface
 * correction of the track contacts.
 * @ghidraAddress USA: 0x8009bb30
 */
#define FIRST_PERSON_CAMERA_TARGET_CONTACT_DAMPING 0.7
/**
 * Offset of the recovery-portal eye and target from the active path sample, along the cross
 * product of the sample direction and the lateral direction.
 * @ghidraAddress USA: 0x8009bb38
 */
#define RECOVERY_CAMERA_HEIGHT 200.0f
/**
 * Fraction of the remaining recovery-portal eye and target displacement taken per update.
 * @ghidraAddress USA: 0x8009bb3c
 */
#define RECOVERY_CAMERA_RESPONSE 0.125f
/**
 * Longest recovery-portal eye step; a longer step is scaled down to this length.
 * @ghidraAddress USA: 0x8009bb40
 */
#define RECOVERY_CAMERA_EYE_STEP_LIMIT 14.0f
/**
 * Divisor applied to a recovery-portal eye step shorter than the limit.
 * @ghidraAddress USA: 0x8009bb44
 */
#define RECOVERY_CAMERA_EYE_MINIMUM_DIVISOR 1.0f
/**
 * Converts the length of a long recovery-portal eye step to its divisor.
 * @ghidraAddress USA: 0x8009bb48
 */
#define RECOVERY_CAMERA_EYE_DIVISOR_SCALE (1.0f / RECOVERY_CAMERA_EYE_STEP_LIMIT)
/**
 * Longest recovery-portal target step; a longer step is scaled down to this length.
 * @ghidraAddress USA: 0x8009bb4c
 */
#define RECOVERY_CAMERA_TARGET_STEP_LIMIT 14.0f
/**
 * Divisor applied to a recovery-portal target step shorter than the limit.
 * @ghidraAddress USA: 0x8009bb50
 */
#define RECOVERY_CAMERA_TARGET_MINIMUM_DIVISOR 1.0f
/**
 * Converts the length of a long recovery-portal target step to its divisor.
 * @ghidraAddress USA: 0x8009bb54
 */
#define RECOVERY_CAMERA_TARGET_DIVISOR_SCALE (1.0f / RECOVERY_CAMERA_TARGET_STEP_LIMIT)
/**
 * Multiplier of the chase eye distance in the extended chase mode.
 * @ghidraAddress USA: 0x8009ba24
 */
#define EXTENDED_CHASE_CAMERA_DISTANCE_SCALE 1.2f
/**
 * Multiplier of the chase eye height in the extended chase mode.
 * @ghidraAddress USA: 0x8009ba28
 */
#define EXTENDED_CHASE_CAMERA_HEIGHT_SCALE 20.0f
/**
 * Distance and height multiplier of the chase eye offset in the normal chase mode.
 * @ghidraAddress USA: 0x8009ba2c
 */
#define CHASE_CAMERA_UNIT_SCALE 1.0f
/**
 * Multiplier of the racer gravity acceleration subtracted from the desired chase up vector.
 * @ghidraAddress USA: 0x8009ba30
 */
#define CHASE_CAMERA_GRAVITY_SCALE 10.0f
/**
 * Fraction of the gap to the desired up vector closed per chase update.
 * @ghidraAddress USA: 0x8009ba38
 */
#define CHASE_CAMERA_UP_RESPONSE 0.1
/**
 * Chase target height above the chassis point, along the camera up vector.
 * @ghidraAddress USA: 0x8009ba40
 */
#define CHASE_CAMERA_TARGET_HEIGHT 70.0f
/**
 * Position of the chase target between the rear and front chassis endpoints, from the rear.
 * @ghidraAddress USA: 0x8009ba44
 */
#define CHASE_CAMERA_TARGET_CHASSIS_FRACTION 0.5f
/**
 * Multiplier of the sideways chase target offset, taken from the component of the desired up
 * vector along the lateral camera axis.
 * @ghidraAddress USA: 0x8009ba48
 */
#define CHASE_CAMERA_TARGET_ROLL_SCALE 8.0f
/**
 * Smallest projection of the chase direction on the active path direction before the path
 * direction is added to it.
 * @ghidraAddress USA: 0x8009ba50
 */
#define CHASE_CAMERA_MINIMUM_FORWARD_PROJECTION 0.3
/**
 * Chase eye height for a full-screen viewport.
 * @ghidraAddress USA: 0x8009ba58
 */
#define CHASE_CAMERA_FULL_HEIGHT 5.0f
/**
 * Chase eye distance for a full-screen viewport.
 * @ghidraAddress USA: 0x8009ba5c
 */
#define CHASE_CAMERA_FULL_DISTANCE 300.0f
/**
 * Chase eye height for a horizontal half viewport while g_nFinishDetectionDisabled is
 * non-zero and the loaded track is not RACER_ALTERNATE_MOVEMENT_SCENE.
 * @ghidraAddress USA: 0x8009ba60
 */
#define CHASE_CAMERA_HORIZONTAL_RACE_HEIGHT 5.0f
/**
 * Chase eye distance for a horizontal half viewport while g_nFinishDetectionDisabled is
 * non-zero and the loaded track is not RACER_ALTERNATE_MOVEMENT_SCENE.
 * @ghidraAddress USA: 0x8009ba64
 */
#define CHASE_CAMERA_HORIZONTAL_RACE_DISTANCE 600.0f
/**
 * Chase eye height for a vertical half viewport while g_nFinishDetectionDisabled is non-zero
 * and the loaded track is not RACER_ALTERNATE_MOVEMENT_SCENE.
 * @ghidraAddress USA: 0x8009ba68
 */
#define CHASE_CAMERA_VERTICAL_RACE_HEIGHT 5.0f
/**
 * Chase eye distance for a vertical half viewport while g_nFinishDetectionDisabled is
 * non-zero and the loaded track is not RACER_ALTERNATE_MOVEMENT_SCENE.
 * @ghidraAddress USA: 0x8009ba6c
 */
#define CHASE_CAMERA_VERTICAL_RACE_DISTANCE 500.0f
/**
 * Chase eye height for a vertical half viewport in the other cases.
 * @ghidraAddress USA: 0x8009ba70
 */
#define CHASE_CAMERA_VERTICAL_MENU_HEIGHT 5.0f
/**
 * Chase eye distance for a vertical half viewport in the other cases.
 * @ghidraAddress USA: 0x8009ba74
 */
#define CHASE_CAMERA_VERTICAL_MENU_DISTANCE 300.0f
/**
 * Chase eye height for a quarter viewport while g_nFinishDetectionDisabled is non-zero and the
 * loaded track is not RACER_ALTERNATE_MOVEMENT_SCENE.
 * @ghidraAddress USA: 0x8009ba78
 */
#define CHASE_CAMERA_QUARTER_RACE_HEIGHT 5.0f
/**
 * Chase eye distance for a quarter viewport while g_nFinishDetectionDisabled is non-zero and
 * the loaded track is not RACER_ALTERNATE_MOVEMENT_SCENE.
 * @ghidraAddress USA: 0x8009ba7c
 */
#define CHASE_CAMERA_QUARTER_RACE_DISTANCE 500.0f
/**
 * Chase eye height for a horizontal half or quarter viewport in the other cases.
 * @ghidraAddress USA: 0x8009ba80
 */
#define CHASE_CAMERA_HALF_MENU_HEIGHT 5.0f
/**
 * Chase eye distance for a horizontal half or quarter viewport in the other cases.
 * @ghidraAddress USA: 0x8009ba84
 */
#define CHASE_CAMERA_HALF_MENU_DISTANCE 400.0f
/**
 * Chase eye acceleration per unit of displacement from the desired eye while
 * g_nFinishDetectionDisabled is zero or the loaded track is RACER_ALTERNATE_MOVEMENT_SCENE.
 * @ghidraAddress USA: 0x8009ba88
 */
#define CHASE_CAMERA_RACE_SPRING 0.043
/**
 * Chase eye acceleration per unit of displacement from the desired eye in the other cases.
 * @ghidraAddress USA: 0x8009ba90
 */
#define CHASE_CAMERA_MENU_SPRING 0.443
/**
 * Factor applied to the chase eye velocity after each move.
 * @ghidraAddress USA: 0x8009ba98
 */
#define CHASE_CAMERA_VELOCITY_DAMPING 0.8
/**
 * Share of the chase eye velocity compared with the racer velocity when the eye follows it.
 * @ghidraAddress USA: 0x8009baa0
 */
#define CHASE_CAMERA_VELOCITY_FOLLOW_SCALE 0.85
/**
 * Fraction of the gap to the racer velocity added to the chase eye velocity per update.
 * @ghidraAddress USA: 0x8009baa8
 */
#define CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE 0.44
/**
 * Smallest distance from the chase target at which the eye is placed.
 * @ghidraAddress USA: 0x8009bab0
 */
#define CHASE_CAMERA_MINIMUM_DISTANCE 200.0f
/**
 * Largest distance from the racer at which the chase eye runs the track movement probe.
 * @ghidraAddress USA: 0x8009bab4
 */
#define CHASE_CAMERA_COLLISION_RANGE 900.0f
/**
 * Longest movement-probe correction applied to the chase eye; a longer one is discarded.
 * @ghidraAddress USA: 0x8009bab8
 */
#define CHASE_CAMERA_MAXIMUM_CORRECTION 100.0f
/**
 * Multiplier of the racer gravity acceleration subtracted from the desired up vector in the
 * alternate chase mode.
 * @ghidraAddress USA: 0x8009babc
 */
#define ALTERNATE_CHASE_CAMERA_GRAVITY_SCALE 10.0f
/**
 * Fraction of the gap to the desired up vector closed per alternate chase update.
 * @ghidraAddress USA: 0x8009bac0
 */
#define ALTERNATE_CHASE_CAMERA_UP_RESPONSE 0.1
/**
 * Alternate chase target height above the chassis point, along the camera up vector.
 * @ghidraAddress USA: 0x8009bac8
 */
#define ALTERNATE_CHASE_CAMERA_TARGET_HEIGHT 70.0f
/**
 * Position of the alternate chase target between the rear and front chassis endpoints,
 * from the rear.
 * @ghidraAddress USA: 0x8009bacc
 */
#define ALTERNATE_CHASE_CAMERA_TARGET_CHASSIS_FRACTION 0.5f
/**
 * Multiplier of the sideways alternate chase target offset, taken from the component of the
 * desired up vector along the lateral camera axis.
 * @ghidraAddress USA: 0x8009bad0
 */
#define ALTERNATE_CHASE_CAMERA_TARGET_ROLL_SCALE 8.0f
/**
 * Smallest projection of the alternate chase direction on the active path direction before
 * the path direction is added to it.
 * @ghidraAddress USA: 0x8009bad8
 */
#define ALTERNATE_CHASE_CAMERA_MINIMUM_FORWARD_PROJECTION 0.3
/**
 * Alternate chase eye acceleration per unit of displacement from the desired eye.
 * @ghidraAddress USA: 0x8009bae0
 */
#define ALTERNATE_CHASE_CAMERA_SPRING 0.023
/**
 * Factor applied to the alternate chase eye velocity after each move.
 * @ghidraAddress USA: 0x8009bae8
 */
#define ALTERNATE_CHASE_CAMERA_VELOCITY_DAMPING 0.8
/**
 * Share of the alternate chase eye velocity compared with the racer velocity when the eye
 * follows it.
 * @ghidraAddress USA: 0x8009baf0
 */
#define ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_SCALE 0.75
/**
 * Fraction of the gap to the racer velocity added to the alternate chase eye velocity per
 * update.
 * @ghidraAddress USA: 0x8009baf8
 */
#define ALTERNATE_CHASE_CAMERA_VELOCITY_FOLLOW_RESPONSE 0.44
/**
 * Smallest distance from the alternate chase target at which the eye is placed.
 * @ghidraAddress USA: 0x8009bb00
 */
#define ALTERNATE_CHASE_CAMERA_MINIMUM_DISTANCE 200.0f

#endif
