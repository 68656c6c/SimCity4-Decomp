#include "cSC4PathInfo.h"

#pragma code_seg(".text$005403A0")
bool cSC4PathInfo::UseElevation() const
{
    return (flags & 1) != 0;
}
#pragma code_seg()
