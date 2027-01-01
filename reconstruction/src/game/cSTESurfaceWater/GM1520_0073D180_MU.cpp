#include "cSTESurfaceWater.h"

#pragma code_seg(".text$0073D180")
void cSTESurfaceWater::ResetWaterToSeaLevel(const SC4Rect<int32_t> &area)
{
    for (int z = area.top; z <= area.bottom; z++)
    {
        int index = terrain->vertexCountX * z + area.left;
        for (int x = area.left; x <= area.right; x++, index++)
        {
            cSTEWaterVertex &vertex = vertices[index];
            vertex.depth = terrain->seaLevel - terrain->vertices[index].height;
            vertex.source = 0.0f;
            vertex.stepDepth[0] = 0.0f;
            vertex.stepDepth[1] = 0.0f;
            vertex.sediment = 0.0f;
        }
    }
}
#pragma code_seg()
