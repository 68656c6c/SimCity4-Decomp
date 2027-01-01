#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"
extern float DAT_00a81054;
#pragma code_seg(".text$00745950")
bool cSTETerrain::IsWaterVertex(int32_t i) const
{
    return surfaceWater->vertices[i].depth > DAT_00a81054;
}
#pragma code_seg()
