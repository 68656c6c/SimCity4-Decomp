#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053E870")
uint32_t cSC4PathInfo::GetPathsFromEntryEdge(int32_t pathType, uint8_t entryEdge, std::vector<uint32_t> &pathKeys) const
{
    int count = 0;
    pathKeys.clear();
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        uint32_t key = (*it).first;
        if ((key & 0xf0000000) == 0)
        {
            if (((key >> 24) & 0xf) == pathType && (uint8_t)(key >> 8) == entryEdge)
            {
                pathKeys.push_back(key);
                ++count;
            }
        }
    }
    return count;
}
#pragma code_seg()

