#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053F000")
bool cSC4PathInfo::GetJunctionKeys(int32_t pathType, uint8_t entryEdge, std::vector<uint32_t> &pathKeys) const
{
    pathKeys.clear();
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it) {
        uint32_t key = (*it).first;
        if ((uint8_t)(key >> 8) == entryEdge && ((key >> 24) & 0xf) == pathType && ((*it).second.flags & 1))
            pathKeys.push_back(key);
    }
    return !pathKeys.empty();
}
#pragma code_seg()

