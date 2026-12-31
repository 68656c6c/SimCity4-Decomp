#include "cSC4PathInfo.h"
#pragma intrinsic(sqrt)

inline float Length(const cS3DVector3 &v) { return (float)sqrt(v.x * v.x + (v.y * v.y + v.z * v.z)); }
extern float DAT_00b228c4_0053ECE0;
#pragma code_seg(".text$0053ECE0")
int32_t cSC4PathInfo::SnapPointToAnyPath(cS3DVector3 &point, int32_t type, uint32_t *keyOut) const
{
    int result = -1;
    float best = 3.4028235e+38f;
    cS3DVector3 snapped(DAT_00b228c4_0053ECE0, DAT_00b228c4_0053ECE0, DAT_00b228c4_0053ECE0);
    cS3DVector3 original;
    original = point;
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        uint32_t key = (*it).first;
        if ((key & 0xf0000000) == 0 && (type == 0 || ((key >> 24) & 0xf) == type))
        {
            snapped = original;
            int segment = SnapPointToPath(snapped, &(*it).second.points);
            if (segment != -1)
            {
                cS3DVector3 delta;
                delta = snapped - original;
                float distance = Length(delta);
                if (distance < best)
                {
                    best = distance;
                    result = segment;
                    point = snapped;
                    if (keyOut)
                        *keyOut = key;
                    if (distance <= 0.001f)
                        break;
                }
            }
        }
    }
    return result;
}
#pragma code_seg()
