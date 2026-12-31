#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053EC40")
void cSC4PathInfo::OffsetBy(float x, float y, float z)
{
    tPathMap::iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        for (tPathPoints::iterator p = (*it).second.points.begin(); p != (*it).second.points.end(); ++p)
        {
            p->x = x + p->x;
            p->y = y + p->y;
            p->z = z + p->z;
        }
    }
}
#pragma code_seg()

