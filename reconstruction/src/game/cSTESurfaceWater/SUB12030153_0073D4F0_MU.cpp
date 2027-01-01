#include "cSTESurfaceWater.h"

#define RAISE_TO_WATER_0073D4F0(vertex) { int i = (vertex); depth = vertices[i].depth; level = depth + terrain->vertices[i].height; if (depth > 0.0f && highest < level) highest = level; }

#pragma code_seg(".text$0073D4F0")
// The highest water level at the vertex and its neighbors, at least the sea level.
float cSTESurfaceWater::AltitudeAtWhichFloodingWillOccur(int32_t x, int32_t z)
{
    float depth, level;
    int index = terrain->GetVertIndex(x, z);
    float highest = terrain->seaLevel;
    RAISE_TO_WATER_0073D4F0(index);
    int32_t vertexX, vertexZ;
    terrain->GetVertex(index, vertexX, vertexZ);
    unsigned char neighbors = terrain->GetNeighbors(vertexX, vertexZ);
    if (neighbors & 0x01) RAISE_TO_WATER_0073D4F0(terrain->neighborOffsets[0] + index);
    if (neighbors & 0x02) RAISE_TO_WATER_0073D4F0(terrain->neighborOffsets[1] + index);
    if (neighbors & 0x04) RAISE_TO_WATER_0073D4F0(terrain->neighborOffsets[2] + index);
    if (neighbors & 0x08) RAISE_TO_WATER_0073D4F0(terrain->neighborOffsets[3] + index);
    if (neighbors & 0x10) RAISE_TO_WATER_0073D4F0(terrain->neighborOffsets[4] + index);
    if (neighbors & 0x20) RAISE_TO_WATER_0073D4F0(terrain->neighborOffsets[5] + index);
    if (neighbors & 0x40) RAISE_TO_WATER_0073D4F0(terrain->neighborOffsets[6] + index);
    if (neighbors & 0x80) RAISE_TO_WATER_0073D4F0(terrain->neighborOffsets[7] + index);
    return highest;
}
#pragma code_seg()
