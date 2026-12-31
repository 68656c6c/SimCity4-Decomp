#include "cSC4PathInfo.h"
extern const float DAT_00a81054;
#pragma code_seg(".text$0053DD90")
float cSC4PathInfo::GetPathLength(uint32_t pathKey) const
{
    float length = DAT_00a81054;
    tPathMap::const_iterator it = paths.find(pathKey);
    if (it != paths.end())
        length = it->second.length;
    return length;
}
#pragma code_seg()
