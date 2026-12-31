#include "cSC4PathInfo.h"

#pragma code_seg(".text$0053E740")
bool cSC4PathInfo::GetStopPoint(cS3DVector3 &out, uint32_t key) const
{
    tPathMap::const_iterator found = paths.find(key);
    if (found != paths.end())
    {
        out = (*found).second.points.front();
        return true;
    }
    uint32_t wild = (key & 0x0fffffff) | 0x10000000;
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        uint32_t stop = (*it).first;
        uint32_t mask = 0xffffffff;
        if ((uint8_t)(stop >> 8) == 0xff)
        {
            mask = 0xffff00ff;
        }
        if ((uint8_t)stop == 0xff)
        {
            mask &= 0xffffff00;
        }
        if ((uint8_t)(key >> 8) == 0xff)
        {
            mask &= 0xffff00ff;
        }
        if ((uint8_t)key == 0xff)
        {
            mask &= 0xffffff00;
        }
        if ((stop & mask) == (wild & mask))
        {
            break;
        }
    }
    if (it != paths.end())
    {
        out = (*it).second.points.front();
        return true;
    }
    return false;
}
#pragma code_seg()
