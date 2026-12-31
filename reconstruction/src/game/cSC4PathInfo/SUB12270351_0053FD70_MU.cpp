#pragma intrinsic(sqrt)
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4PathInfo.h"
#include "SC4Rect.h"

#pragma code_seg(".text$0053FD70")
void cSC4PathInfo::MakeTunnelPaths(cISC4NetworkOccupant *from, cISC4NetworkOccupant *to)
{
    SC4Rect<int32_t> fromRect, toRect;
    from->AsOccupant()->GetBoundingCityCells(fromRect);
    to->AsOccupant()->GetBoundingCityCells(toRect);
    uint8_t direction = 0;
    if (fromRect.left < toRect.left) direction = 2;
    else if (fromRect.top < toRect.top) direction = 3;
    else if (fromRect.left > toRect.left) direction = 0;
    else if (fromRect.top > toRect.top) direction = 1;
    cISC4PathInfo *otherInfo = to->GetPathInfo();
    if (otherInfo)
    {
        tPathMap::iterator it;
        for (it = paths.begin(); it != paths.end(); ++it)
        {
            uint32_t key = (*it).first;
            if ((uint8_t)key == direction)
            {
                std::vector<cS3DVector3> &points = (*it).second.points;
                const std::vector<cS3DVector3> *other = otherInfo->GetPath(key, 0);
                if (other && !other->empty())
                {
                    cS3DVector3 first = other->front();
                    cS3DVector3 last = points.back();
                    cS3DVector3 d = last - first;
                    if ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) > 1.0f)
                        points.push_back(first);
                }
            }
        }
    }
}
#pragma code_seg()
