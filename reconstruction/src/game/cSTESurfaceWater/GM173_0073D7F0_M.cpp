#include "cSTESurfaceWater.h"

#pragma code_seg(".text$0073D7F0")
int32_t cSTESurfaceWater::GetWaterType(int32_t x, int32_t z)
{
    int index = terrain->GetVertIndex(x, z);
    float depth = vertices[index].depth;
    if (depth <= 0.0f) return 0;
    if (depth + terrain->vertices[index].height <= terrain->seaLevel) return 3;
    return 2;
}
#pragma code_seg()
