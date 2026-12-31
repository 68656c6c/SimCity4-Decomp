#include "cSC4PathInfo.h"
#pragma intrinsic(sqrt)

extern float kZeroF_b228c4_0053EE90;
#pragma code_seg(".text$0053EE90")
bool cSC4PathInfo::GetDispatchDestination(int32_t type, const cS3DVector3 &pt, cS3DVector3 &out, uint32_t *outKey) const
{
    bool found = false;
    float best = 0.0f;
    cS3DVector3 mid(kZeroF_b228c4_0053EE90, kZeroF_b228c4_0053EE90, kZeroF_b228c4_0053EE90);
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        uint32_t key = (*it).first;
        if (type == 0 || ((key >> 24) & 0xf) == type)
        {
            if (GetPathMidpoint(&(*it).second.points, mid))
            {
                cS3DVector3 d;
                d = pt - mid;
                if (!UseElevation())
                    d.y = 0.0f;
                float len = (float)sqrt(d.x * d.x + (d.y * d.y + d.z * d.z));
                if (len > best)
                {
                    best = len;
                    out = mid;
                    if (outKey)
                        *outKey = key;
                    found = true;
                }
            }
        }
    }
    return found;
}
#pragma code_seg()
