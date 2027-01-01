#include "cSTESurfaceWater.h"

#pragma code_seg(".text$0073D7C0")
const cS3DVector3 &cSTESurfaceWater::GetWaterVelocity(int32_t x, int32_t z)
{
    return vertices[terrain->GetVertIndex(x, z)].velocity;
}
#pragma code_seg()
