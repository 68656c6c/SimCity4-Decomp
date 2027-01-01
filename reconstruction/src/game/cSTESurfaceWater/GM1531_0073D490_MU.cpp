#include "cSTESurfaceWater.h"

#pragma code_seg(".text$0073D490")
bool cSTETerrain::BrushFnRain(int32_t index, const tBrushContext &context)
{
    if (context.value != context.component->emptyValue) {
        cSTESurfaceWater *water = surfaceWater;
        water->vertices[index].stepDepth[water->currentStep] += context.strength * 0.1f;
    }
    return false;
}
#pragma code_seg()
