// 0053DA80: GetRandomPathPoint; FP1 V3, by-value normalized temp, res=true;break, loop bound in the for condition.
#include "cRZRandom.h"
#include "cSC4PathInfo.h"

extern const float DAT_00b09fe8_0053DA80;
#pragma intrinsic(sqrt)
#pragma code_seg(".text$0053DA80")
bool cSC4PathInfo::GetRandomPathPoint(uint32_t key, cS3DVector3 &out) const
{
    bool res = false;
    float len = 0;
    const tPathPoints *path = GetPath(key, &len);
    if (path) {
        cRZRandom rnd_0053DA80(-1);
        float r = rnd_0053DA80.RandomDoubleRangeUniform(0.0, len);
        for (unsigned i = 0; i < path->size() - 1; i++) {
            cS3DVector3 d = (*path)[i + 1] - (*path)[i];
            float l = d.Length();
            if (r < l) {
                cS3DVector3 dir = d * (DAT_00b09fe8_0053DA80 / d.Length());
                out = dir * r + (*path)[i];
                res = true; break;
            }
            r -= l;
        }
    }
    return res;
}
#pragma code_seg()
