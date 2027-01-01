#include "cISC4City.h"
#include "cSTESurfaceWater.h"

extern cISC4City *DAT_00b43cec_0073CEF0;

#pragma code_seg(".text$0073CEF0")
bool cSTESurfaceWater::IsNavigable(cS3DVector3 position, int32_t radius, cISC4Lot *lot) const
{
    int32_t cellX, cellZ;
    DAT_00b43cec_0073CEF0->PositionToCell(position.x, position.z, cellX, cellZ);
    return IsNavigable(cellX, cellZ, radius, lot);
}
#pragma code_seg()
