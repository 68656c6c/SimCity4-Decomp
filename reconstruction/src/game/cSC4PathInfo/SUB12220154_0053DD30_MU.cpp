#include "cSC4PathInfo.h"

#pragma code_seg(".text$0053DD30")
const cISC4PathInfo::tPathPoints *cSC4PathInfo::GetPath(uint32_t key, float *length) const
{
    const tPath *result = 0;
    tPathMap::const_iterator it;
    it = paths.find(key);
    if (it != paths.end()) {
        result = &(*it).second;
        if (length)
            *length = result->length;
    }
    return &result->points;
}
#pragma code_seg()
