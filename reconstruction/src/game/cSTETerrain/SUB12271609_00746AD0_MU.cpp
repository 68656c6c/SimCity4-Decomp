#include <math.h>
#pragma intrinsic(sqrt)
#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"

extern float gMinErosionRate_00746AD0;      // 0x00B0D5B8
extern float gMaxErosionRate_00746AD0;      // 0x00B0D5BC
extern float gMinErosionSlope_00746AD0;     // 0x00B0D5C0
extern float gMaxErosionSlope_00746AD0;     // 0x00B0D5C4
extern float gRainRate_00746AD0;            // 0x00B0D5A8
extern float gSedimentCapacity_00746AD0;    // 0x00B0D5AC
extern float gDepositionRate_00746AD0;      // 0x00B0D5B0

#pragma code_seg(".text$00746AD0")
void cSTETerrain::DoWaterErosion(const SC4Rect<int32_t> &area, int32_t passes)
{
    float floodLevel = seaLevel - 15.0f;
    static float diagonalScale = (float)(1.0 / sqrt(2.0));
    float slopeFactor = (gMaxErosionRate_00746AD0 - gMinErosionRate_00746AD0) / (gMaxErosionSlope_00746AD0 - gMinErosionSlope_00746AD0);

    for (int z = area.top; z <= area.bottom; z++)
    {
        int idx = vertexCountX * z + area.left;
        for (int x = area.left; x <= area.right; x++, idx++)
        {
            if (vertices[idx].height < floodLevel)
                surfaceWater->vertices[idx].depth = floodLevel - vertices[idx].height;
            else
                surfaceWater->vertices[idx].depth = 0.0f;
            surfaceWater->vertices[idx].sediment = 0.0f;
        }
    }

    for (int pass = 0; pass < passes; pass++)
    {
        for (z = area.top; z <= area.bottom; z++)
        {
            int idx = vertexCountX * z + area.left;
            for (int x = area.left; x <= area.right; x++, idx++)
            {
                if (vertices[idx].height > floodLevel)
                {
                    float rain = gRainRate_00746AD0 * vertices[idx].height;
                    surfaceWater->vertices[idx].depth += rain;
                }
            }
        }
        for (z = area.top; z <= area.bottom; z++)
        {
            int idx = vertexCountX * z + area.left;
            for (int x = area.left; x <= area.right; x++, idx++)
            {
                cSTETerrainVertex &cell = vertices[idx];
                cSTEWaterVertex &surface = surfaceWater->vertices[idx];
                if (surfaceWater->vertices[idx].depth <= 0.0f)
                    continue;
                if (cell.height < floodLevel)
                {
                    surface.depth = floodLevel - cell.height;
                    continue;
                }
                int target;
                int direction;
                float flow;
                if (z == area.top || z == area.bottom || x == area.left || x == area.right)
                {
                    target = -1;
                    flow = surface.depth;
                }
                else
                {
                    direction = GetNeighborWithLowestWaterLevel(idx);
                    if (direction < 0)
                        continue;
                    target = neighborOffsets[direction] + idx;
                    flow = ((surface.depth + cell.height) - (surfaceWater->vertices[target].depth + vertices[target].height)) * 0.5f;
                    if (flow > surface.depth)
                        flow = surface.depth;
                }
                if (flow > 0.0f)
                {
                    float moved = 0.0f;
                    float capacity = gSedimentCapacity_00746AD0 * flow;
                    if (capacity < surface.sediment)
                    {
                        moved = capacity;
                        surface.sediment -= capacity;
                    }
                    else
                    {
                        float slope;
                        if (target >= 0)
                        {
                            slope = cell.height - vertices[target].height;
                            if (direction & 1)
                                slope *= diagonalScale;
                        }
                        else
                            slope = 0.0f;
                        float rate;
                        if (slope <= gMinErosionSlope_00746AD0)
                            rate = gMinErosionRate_00746AD0;
                        else if (slope >= gMaxErosionSlope_00746AD0)
                            rate = gMaxErosionRate_00746AD0;
                        else
                            rate = (slope - gMinErosionSlope_00746AD0) * slopeFactor + gMinErosionRate_00746AD0;
                        if (!(vertices[idx].flags & 0x4000))
                        {
                            float eroded = (capacity - surface.sediment) * rate;
                            cell.height -= eroded;
                            moved = eroded + surface.sediment;
                            surface.sediment = 0.0f;
                        }
                    }
                    surface.depth -= flow;
                    if (target >= 0 && vertices[target].height > floodLevel)
                    {
                        surfaceWater->vertices[target].depth += flow;
                        surfaceWater->vertices[target].sediment += moved;
                    }
                    if (surface.depth <= 0.0f)
                        surface.sediment = 0.0f;
                    else if (surface.sediment > 0.0f && !(vertices[idx].flags & 0x4000))
                    {
                        float deposit = gDepositionRate_00746AD0 * surface.sediment;
                        cell.height += deposit;
                        surface.sediment -= deposit;
                    }
                }
            }
        }
    }

    SC4Rect<int32_t> borders;
    borders.top = area.top - 1;
    borders.left = area.left - 1;
    borders.right = area.right + 1;
    borders.bottom = area.bottom + 1;
    if (borders.top < 0)
        borders.top = 0;
    if (borders.left < 0)
        borders.left = 0;
    if (borders.right > static_cast<int32_t>(cellCountX))
        borders.right = cellCountX;
    if (borders.bottom > static_cast<int32_t>(cellCountZ))
        borders.bottom = cellCountZ;
    surfaceWater->ResetWaterToSeaLevel(borders);
}
#pragma code_seg()
