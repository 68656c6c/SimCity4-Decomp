#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053D060")
bool cSC4PathInfo::GetStopPoint(cS3DVector3 &point, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const
{
    return GetStopPoint(point, ((((pathType | 0x10) << 8 | lane) << 8 | entryEdge) << 8) | exitEdge);
}
#pragma code_seg()
