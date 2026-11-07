#ifndef XG1_SPINNINGBLAST_DRAFT_H
#define XG1_SPINNINGBLAST_DRAFT_H

#include "areaexplosion.h"

/** @ghidraAddress USA: 0x8009c8b8 */
#define SPINNING_BLAST_HALO_UP_Y 1.0f
/** @ghidraAddress USA: 0x8009c8bc */
#define SPINNING_BLAST_ROTATION_SCALE (1.0f / 16.0f)
/** @ghidraAddress USA: 0x8009c8c0 */
#define SPINNING_BLAST_SHELL_UP_Y 1.0f

/** @ghidraAddress USA: 0x8013dff8 */
extern Gfx g_adSpinningAreaBlastShell[28];

/**
 * @stub Exact instruction matching remains unfinished.
 * @ghidraAddress USA: 0x800b9244
 */
void RenderSpinningAreaBlast(RacerCameraState *camera, AreaExplosion *object, s32 bufferIndex);

#endif
