#include "common/matrix.h"
#include "common/orientationmatrix.h"
#include "n64/graphics/matrix.h"
#include "n64/weapon/weaponcontroller.h"
#include "n64/weapon/weaponcontrols.h"
#include "n64/weapon/weaponrender_types.h"
#include "n64/weapon/weaponupdate.h"

void UpdateHalfScaleWeaponMount(RacerWeaponControllerCandidate *controller) {
    RacerState *racer = controller->racer;
    f32 point[3];
    f32 transformed[3];
    f32 scale[4][4];
    f32 orientation[4][4];
    f32 transform[4][4];
    f32 scaleFactor;

    CalculateWeaponAttachmentDisplacement(&controller->renderable.scene);
    controller->renderable.position[0] += racer->chassisEndpoints[1][0];
    controller->renderable.position[1] += racer->chassisEndpoints[1][1];
    controller->renderable.position[2] += racer->chassisEndpoints[1][2];

    scaleFactor = g_flHalfScaleWeaponMountScale;
    BuildScaleMatrix4x4(scale, scaleFactor, scaleFactor, scaleFactor);
    BuildDirectionUpOrientationMatrixF(
        orientation,
        racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0],
        racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1],
        racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2],
        controller->upVector[0],
        controller->upVector[1],
        controller->upVector[2]);
    MultiplyMatrices4x4AliasSafe(orientation, scale, transform);

    point[0] = 0.0f;
    point[1] = g_flHalfScaleWeaponMountLocalHeight;
    point[2] = 0.0f;
    TransformPointByAffineMatrix(transform, point, transformed);
    racer->weaponMountPositions[0][0] = transformed[0] + controller->renderable.position[0];
    racer->weaponMountPositions[0][1] = transformed[1] + controller->renderable.position[1];
    racer->weaponMountPositions[0][2] = transformed[2] + controller->renderable.position[2];
}

void UpdateCompoundScaleWeaponMount(RacerWeaponControllerCandidate *controller) {
    RacerState *racer = controller->racer;
    f32 point[3];
    f32 transformed[3];
    f32 firstScale[4][4];
    f32 transform[4][4];
    f32 firstScaleFactor;
    f32 secondScaleFactor;
    f32 mountZ;
    f32 racerZ;

    CalculateWeaponAttachmentDisplacement(&controller->renderable.scene);
    controller->renderable.position[0] += racer->chassisEndpoints[1][0];
    controller->renderable.position[1] += racer->chassisEndpoints[1][1];
    mountZ = controller->renderable.position[2];
    racerZ = racer->chassisEndpoints[1][2];
    firstScaleFactor = g_flCompoundMountFirstScale;
    controller->renderable.position[2] = mountZ + racerZ;
    BuildScaleMatrix4x4(firstScale, firstScaleFactor, firstScaleFactor, firstScaleFactor);
    BuildDirectionUpOrientationMatrixF(
        transform,
        racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0],
        racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1],
        racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2],
        controller->upVector[0],
        controller->upVector[1],
        controller->upVector[2]);
    MultiplyMatrices4x4AliasSafe(transform, firstScale, firstScale);
    secondScaleFactor = g_flCompoundMountSecondScale;
    BuildScaleMatrix4x4(transform, secondScaleFactor, secondScaleFactor, secondScaleFactor);
    MultiplyMatrices4x4AliasSafe(transform, firstScale, transform);
    point[0] = g_adCompoundMountLocalPoint[0];
    point[1] = g_adCompoundMountLocalPoint[1];
    point[2] = g_adCompoundMountLocalPoint[2];
    TransformPointByAffineMatrix(transform, point, transformed);
    racer->weaponMountPositions[0][0] = transformed[0] + controller->renderable.position[0];
    racer->weaponMountPositions[0][1] = transformed[1] + controller->renderable.position[1];
    racer->weaponMountPositions[0][2] = transformed[2] + controller->renderable.position[2];
}

void UpdateVerticallySeparatedWeaponMounts(WeaponUpdateControllerCandidate *controller) {
    WeaponUpdateRacerCandidate *racer = controller->racer;
    f32 point[3];
    f32 transformed[3];
    f32 orientation[4][4];

    CalculateWeaponAttachmentDisplacement(&controller->renderable.scene);
    controller->renderable.position[0] += racer->chassisEndpoints[1][0];
    controller->renderable.position[1] += racer->chassisEndpoints[1][1];
    controller->renderable.position[2] += racer->chassisEndpoints[1][2];

    BuildDirectionUpOrientationMatrixF(
        orientation,
        racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0],
        racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1],
        racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2],
        controller->upVector[0],
        controller->upVector[1],
        controller->upVector[2]);

    point[0] = 0;
    point[1] = controller->attachmentVerticalOffset;
    point[2] = 0;
    TransformPointByAffineMatrix(orientation, point, transformed);
    racer->weaponMountPositions[0][0] = transformed[0] + controller->renderable.position[0];
    racer->weaponMountPositions[0][1] = transformed[1] + controller->renderable.position[1];
    racer->weaponMountPositions[0][2] = transformed[2] + controller->renderable.position[2];

    point[1] = (f32)((f64)point[1] + g_dVerticallySeparatedWeaponMountSpacing);
    TransformPointByAffineMatrix(orientation, point, transformed);
    racer->weaponMountPositions[1][0] = transformed[0] + controller->renderable.position[0];
    racer->weaponMountPositions[1][1] = transformed[1] + controller->renderable.position[1];
    racer->weaponMountPositions[1][2] = transformed[2] + controller->renderable.position[2];
}
