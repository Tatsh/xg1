#ifndef XG1_N64_PORTALGRID_H
#define XG1_N64_PORTALGRID_H

/**
 * @file
 * Initialisation of the vertex banks and wave grids of portal membranes.
 */

#include "n64/track/portalwaves.h"

/** Membrane styles, bank count, vertex coordinates, and initial vertex attributes. */
enum {
    PORTAL_GRID_TRACK = 0,             /*!< Default one-sided track membrane shape. */
    PORTAL_GRID_RECOVERY = 1,          /*!< Symmetric recovery membrane shape. */
    PORTAL_GRID_BANKS = 2,             /*!< Both allocated vertex banks receive the same grid. */
    PORTAL_GRID_LEFT = -90,            /*!< First local X coordinate before row-width scaling. */
    PORTAL_GRID_COLUMN_SPACING = 20,   /*!< Local X increment between adjacent columns. */
    PORTAL_GRID_NORMAL_STEP = 25,      /*!< Initial second normal byte increment per column. */
    PORTAL_GRID_OPACITY = 128,         /*!< Alpha byte assigned to every vertex. */
    PORTAL_GRID_TEXTURE_MINIMUM = 64,  /*!< Alternating lower texture coordinate in 10.5 units. */
    PORTAL_GRID_TEXTURE_MAXIMUM = 4032 /*!< Alternating upper texture coordinate in 10.5 units. */
};

/** Local vertical scale applied to the selected reversed row-height profile.
 * @ghidraAddress USA: 0x8009ddc8
 */
#define PORTAL_GRID_HEIGHT 180.0f

/** Initialise both ten-by-ten vertex banks and clear the two scalar wave grids.
 * Style one selects a symmetric recovery profile; every other value selects the track
 * profile. Each row scales X from minus ninety through ninety and reverses its height profile.
 * Geometry products round to single precision, truncate to signed integers, and narrow to
 * vertex halfwords. Z and flags become zero; texture coordinates alternate by column and row.
 * Initial normal bytes are zero, column times twenty-five, zero, with alpha one hundred
 * twenty-eight. Wave height and velocity become positive zero after both banks are written.
 * Scene header, bank pointers, simulation tick, and last-normal frame are preserved.
 * @param simulation Writable complete simulation with two writable banks of one hundred vertices.
 * @param style Shape selector; only PORTAL_GRID_RECOVERY chooses the recovery profile.
 * @pre Both banks contain 1,600 writable bytes and are disjoint from simulation storage.
 * The inherited unfinished scene-header fields retain their previous values.
 * @ghidraAddress USA: 0x800d4968
 */
void InitializePortalMembraneGrids(PortalMembraneSimulation *simulation, s32 style);

#endif
