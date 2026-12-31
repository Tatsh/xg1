#include "n64/weapon/articulatedmounts.h"

#include "common/libultra/include/memory.h"
#include "n64/graphics/matrix.h"

void UpdateArticulatedWeaponMounts(RacerWeaponControllerCandidate *controller) {
    RacerState *racer = controller->racer;
    WeaponMountConfiguration *configuration;
    f32 origin[3];
    f32 point[3];
    f32 baseRotation[4][4];
    f32 yaw[4][4];
    f32 part[4][4];
    f32 composed[4][4];
    f32 frames[RACER_WEAPON_MOUNT_COUNT][4][4];
    f32 sides[RACER_WEAPON_MOUNT_COUNT];
    f32 negativeBaseX;
    f32 positiveBaseX;
    f32 baseY;
    f32 baseZ;
    f32 tipY;
    f32 tipZ;
    s32 i;

    memcpy(sides, g_adArticulatedWeaponMountSides, sizeof(sides));
    CalculateWeaponAttachmentDisplacement(&controller->renderable.scene);
    controller->renderable.position[0] += racer->position[0];
    controller->renderable.position[1] += racer->position[1];
    controller->renderable.position[2] += racer->position[2];
    configuration = controller->mountConfiguration;
    BuildDirectionUpOrientationMatrixF(
        frames[ARTICULATED_MOUNT_ORIENTATION],
        racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0],
        racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1],
        racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2],
        controller->upVector[0],
        controller->upVector[1],
        controller->upVector[2]);
    BuildZRotationMatrixDegrees(baseRotation, controller->baseHingeAngle);
    negativeBaseX = g_flArticulatedMountNegativeBaseX;
    baseY = g_flArticulatedMountBaseY;
    baseZ = g_flArticulatedMountBaseZ;
    CopyMatrixWithAddedTranslation(
        baseRotation, frames[ARTICULATED_MOUNT_NEGATIVE_BASE], negativeBaseX, baseY, baseZ);
    BuildZRotationMatrixDegrees(part, controller->tipHingeAngle);
    tipY = g_flArticulatedMountTipY;
    tipZ = g_flArticulatedMountTipZ;
    CopyMatrixWithAddedTranslation(part, yaw, ARTICULATED_MOUNT_NEGATIVE_TIP_X, tipY, tipZ);
    MultiplyMatrices4x4AliasSafe(yaw, baseRotation, yaw);
    CopyMatrixWithAddedTranslation(
        yaw, frames[ARTICULATED_MOUNT_NEGATIVE_TIP], negativeBaseX, baseY, baseZ);
    positiveBaseX = g_flArticulatedMountPositiveBaseX;
    BuildZRotationMatrixDegrees(baseRotation, -controller->baseHingeAngle);
    CopyMatrixWithAddedTranslation(
        baseRotation, frames[ARTICULATED_MOUNT_POSITIVE_BASE], positiveBaseX, baseY, baseZ);
    BuildZRotationMatrixDegrees(part, -controller->tipHingeAngle);
    CopyMatrixWithAddedTranslation(part, yaw, ARTICULATED_MOUNT_POSITIVE_TIP_X, tipY, tipZ);
    MultiplyMatrices4x4AliasSafe(yaw, baseRotation, yaw);
    CopyMatrixWithAddedTranslation(
        yaw, frames[ARTICULATED_MOUNT_POSITIVE_TIP], positiveBaseX, baseY, baseZ);
    BuildYRotationMatrixDegrees(yaw, configuration->yawDegrees);
    origin[0] = 0;
    origin[1] = 0;
    origin[2] = 0;
    for (i = 0; i < RACER_WEAPON_MOUNT_COUNT; i++) {
        if ((controller->activeMountMask >> i) & 1) {
            CopyMatrixWithAddedTranslation(yaw,
                                           part,
                                           configuration->position[0] * sides[i],
                                           configuration->position[1],
                                           configuration->position[2]);
            if (i) {
                /* The hinge composition overwrites the configuration translation. */
                MultiplyMatrices4x4AliasSafe(yaw, frames[i], part);
            }
            MultiplyMatrices4x4AliasSafe(part, frames[ARTICULATED_MOUNT_ORIENTATION], composed);
            TransformPointByAffineMatrix(composed, origin, point);
            racer->weaponMountPositions[i][0] = point[0] + controller->renderable.position[0];
            racer->weaponMountPositions[i][1] = point[1] + controller->renderable.position[1];
            racer->weaponMountPositions[i][2] = point[2] + controller->renderable.position[2];
        }
    }
}
