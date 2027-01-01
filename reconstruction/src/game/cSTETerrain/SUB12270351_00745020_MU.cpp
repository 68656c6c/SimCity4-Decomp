#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"

extern float gDiagonalSlopeLimit_00745020;   // 0x00B4BCF0
extern float gStraightSlopeLimit_00745020;   // 0x00B4BCF4
extern float gErosionRate_00745020;          // 0x00B4B40C
extern float gMinTerrainHeight_00745020;     // 0x00B0D5E0
extern float gMaxTerrainHeight_00745020;     // 0x00B0D5DC

// 0x741710 as in the integrated source, expanded here: bit i is set when neighbour i lies inside the terrain
inline unsigned char GetNeighbors_00745020(int x, int z, unsigned int cellCountX, unsigned int cellCountZ)
{
    unsigned char neighbors = 0xff;
    if (x < 1)
        neighbors = 0x7c;
    if ((unsigned)x >= cellCountX)
        neighbors &= 0xc7;
    if (z < 1)
        neighbors &= 0xf1;
    if ((unsigned)z >= cellCountZ)
        neighbors &= 0x1f;
    return neighbors;
}

#pragma code_seg(".text$00745020")
void cSTETerrain::SmoothenMarkedRegion(const SC4Rect<int32_t> &area, int32_t passes, uint16_t mask)
{
    for (int pass = 0; pass < passes; pass++)
    {
        for (int z = area.top; z <= area.bottom; z++)
        {
            int idx = vertexCountX * z + area.left;
            for (int x = area.left; x <= area.right; x++, idx++)
            {
                bool marked = (vertices[idx].flags & mask) != 0;
                unsigned char neighbors = GetNeighbors_00745020(x, z, cellCountX, cellCountZ);
                unsigned char bit = 1;
                for (int k = 0; k < 8; k++, bit <<= 1)
                {
                    if (!(neighbors & bit))
                        continue;
                    int other = neighborOffsets[k] + idx;
                    bool otherMarked = (vertices[other].flags & mask) != 0;
                    if (!marked && !otherMarked)
                        continue;
                    float amount;
                    float difference = vertices[idx].height - vertices[other].height;
                    float limit = (k & 1) ? gDiagonalSlopeLimit_00745020 : gStraightSlopeLimit_00745020;
                    if (difference > limit)
                    {
                        amount = (difference - limit) * gErosionRate_00745020;
                        if (marked)
                        {
                            cSTETerrainVertex &cell = vertices[idx];
                            if (!(cell.flags & 0x4000))
                            {
                                cSTEWaterVertex &surface = surfaceWater->vertices[idx];
                                cell.height = cell.height - amount;
                                if (cell.height < gMinTerrainHeight_00745020)
                                    cell.height = gMinTerrainHeight_00745020;
                                surface.depth = seaLevel - cell.height;
                            }
                        }
                        if (otherMarked)
                        {
                            cSTETerrainVertex &cell = vertices[other];
                            if (!(cell.flags & 0x4000))
                            {
                                cSTEWaterVertex &surface = surfaceWater->vertices[other];
                                cell.height = cell.height + amount;
                                if (cell.height > gMaxTerrainHeight_00745020)
                                    cell.height = gMaxTerrainHeight_00745020;
                                surface.depth = seaLevel - cell.height;
                            }
                        }
                    }
                    else if (difference < -limit)
                    {
                        amount = (-difference - limit) * gErosionRate_00745020;
                        if (marked)
                        {
                            cSTETerrainVertex &cell = vertices[idx];
                            if (!(cell.flags & 0x4000))
                            {
                                cSTEWaterVertex &surface = surfaceWater->vertices[idx];
                                cell.height = cell.height + amount;
                                if (cell.height > gMaxTerrainHeight_00745020)
                                    cell.height = gMaxTerrainHeight_00745020;
                                surface.depth = seaLevel - cell.height;
                            }
                        }
                        if (otherMarked)
                        {
                            cSTETerrainVertex &cell = vertices[other];
                            if (!(cell.flags & 0x4000))
                            {
                                cSTEWaterVertex &surface = surfaceWater->vertices[other];
                                cell.height = cell.height - amount;
                                if (cell.height < gMinTerrainHeight_00745020)
                                    cell.height = gMinTerrainHeight_00745020;
                                surface.depth = seaLevel - cell.height;
                            }
                        }
                    }
                }
            }
        }
    }
}
#pragma code_seg()
