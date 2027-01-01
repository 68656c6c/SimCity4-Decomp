#include "cSTETerrainView3D.h"

#pragma code_seg(".text$00752700")
bool cSTETerrainView3D::Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit)
{
    return Pick(origin, direction, context, hit, false);
}
#pragma code_seg()
