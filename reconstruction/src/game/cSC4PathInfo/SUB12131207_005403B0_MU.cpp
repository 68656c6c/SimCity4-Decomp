#include "cSC4PathInfo.h"

#pragma code_seg(".text$005403B0")
void cSC4PathInfo::SetUseElevationFlag(bool on)
{
    flags = on ? (flags | 1) : (flags & ~1);
}
#pragma code_seg()
