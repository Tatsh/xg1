#ifndef XG1_WAVINGPANELMESH_H
#define XG1_WAVINGPANELMESH_H

#include "n64/frontend/wavingartwork.h"

/** @ghidraAddress USA: 0x800fcf8c */
void RenderWavingPanelMesh(
    WavingArtworkPanel *panel, s32 opacity, s32 depthTest, s32 alternate, s32 decal);

#endif
