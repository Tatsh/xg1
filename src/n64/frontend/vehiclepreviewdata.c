#include "n64/frontend/vehiclepreviewdata.h"

Vtx g_adVehiclePreviewScanVertices[8] = {
    {{{-100, -100, 16}, 0, {0, 0}, {255, 255, 255, 255}}},
    {{{100, -100, 16}, 0, {0, 0}, {255, 255, 255, 255}}},
    {{{100, 100, 16}, 0, {0, 0}, {255, 255, 255, 255}}},
    {{{-100, 100, 16}, 0, {0, 0}, {255, 255, 255, 255}}},
    {{{-100, -100, -32}, 0, {0, 0}, {255, 255, 128, 96}}},
    {{{100, -100, -32}, 0, {0, 0}, {255, 255, 128, 96}}},
    {{{100, 100, -32}, 0, {0, 0}, {255, 255, 128, 96}}},
    {{{-100, 100, -32}, 0, {0, 0}, {255, 255, 128, 96}}},
};

Gfx g_adVehiclePreviewScanPlanes[4] = {
    gsSPVertex(g_adVehiclePreviewScanVertices, 8, 0),
    gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
    gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
    gsSPEndDisplayList(),
};

Vtx g_adVehiclePreviewTexturedScanVertices[4] = {
    {{{-100, -100, 16}, 0, {0, 0}, {255, 255, 255, 255}}},
    {{{100, -100, 16}, 0, {1024, 0}, {255, 255, 255, 255}}},
    {{{100, 100, 16}, 0, {1024, 1024}, {255, 255, 255, 255}}},
    {{{-100, 100, 16}, 0, {0, 1024}, {255, 255, 255, 255}}},
};

Gfx g_adVehiclePreviewTexturedScanPlane[3] = {
    gsSPVertex(g_adVehiclePreviewTexturedScanVertices, 4, 0),
    gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
    gsSPEndDisplayList(),
};
