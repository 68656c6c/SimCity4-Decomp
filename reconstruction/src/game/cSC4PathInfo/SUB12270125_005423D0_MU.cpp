// flags:
#include "cSC4PathInfo.h"

#pragma code_seg(".text$005423D0")

void cSC4PathInfo::AddReversedPaths()
{
    tPathMap::iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        uint32_t key = (*it).first;
        int type = (key >> 24) & 0xf;
        uint8_t hi = (uint8_t)(key >> 16);
        uint8_t mid = (uint8_t)(key >> 8);
        if ((key & 0xf0000000) == 0 && type == 2)
        {
            uint8_t lo = (uint8_t)key;
            uint32_t newKey = ((type << 8 | hi) << 8 | lo) << 8 | mid;
            tPathMap::iterator found;
            found = paths.find(newKey);
            while (found != paths.end() && hi < 0x1a)
            {
                hi++;
                newKey = ((type << 8 | hi) << 8 | lo) << 8 | mid;
                found = paths.find(newKey);
            }
            if (found == paths.end())
            {
                tPath *path = NewPath(newKey);
                if (path)
                {
                    tPath &src = (*it).second;
                    path->points.reserve(src.points.size());
                    for (std::vector<cS3DVector3>::reverse_iterator r = src.points.rbegin(); r != src.points.rend(); ++r)
                        path->points.push_back(*r);
                    path->length = src.length;
                    path->flags = src.flags;
                }
            }
        }
    }
}

#pragma code_seg()
