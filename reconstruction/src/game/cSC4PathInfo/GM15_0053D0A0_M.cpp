#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053D0A0")
bool cSC4PathInfo::IsIntersection(int32_t pathType) const
{
    if (pathType)
        return isIntersection[pathType];
    return (flags & 2) ? true : false;
}
#pragma code_seg()
