#include "cSC4PathInfo.h"
#pragma intrinsic(sqrt)

__forceinline float Distance_005403F0(const cS3DVector3 &a, const cS3DVector3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return (float)sqrt(dx * dx + dy * dy + dz * dz);
}

#pragma code_seg(".text$005403F0")

void cSC4PathInfo::RemoveDuplicatePaths()
{
    tPathMap::iterator it;
    for (it = paths.begin(); it != paths.end(); )
    {
        uint32_t key = it->first;
        bool found = false;
        tPathMap::iterator other;
        for (other = paths.begin(); other != paths.end(); ++other)
        {
            if (key != other->first && ((other->first ^ key) & 0xff00ffff) == 0
                && Distance_005403F0(it->second.points.front(), other->second.points.front()) < 1.0f
                && Distance_005403F0(it->second.points.back(), other->second.points.back()) < 1.0f)
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            paths.erase(it);
            it = paths.begin();
        }
        else
            ++it;
    }
}

#pragma code_seg()
