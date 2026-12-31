#include "cSC4PathInfo.h"
#pragma intrinsic(sqrt)
extern const float DAT_00b09fe8_0053D6C0;
#pragma code_seg(".text$0053D6C0")
bool cSC4PathInfo::GetDestinationPoint(const tPathPoints *path, const cS3DVector3 &from, cS3DVector3 &out, int32_t &idx) const
{
    bool found = false;
    float best = 3.4028235e38f;
    if (idx < 0 || (unsigned)idx >= path->size())
        idx = 0;
    cS3DVector3 d = path->back() - path->front();
    double inv = DAT_00b09fe8_0053D6C0 / d.Length();
    cS3DVector3 n = d * inv;
    int i = 0;
    for (const cS3DVector3 *p = path->begin(); p != path->end(); ++p, ++i)
    {
        if (i >= idx)
        {
            cS3DVector3 v;
            v = *p - from;
            if (!UseElevation())
                v.y = 0.0f;
            float len = v.Length();
            if (len > 0.0f)
            {
                double k = DAT_00b09fe8_0053D6C0 / v.Length();
                cS3DVector3 u = v; u.x *= k; u.y *= k; u.z *= k;
                if (n.Dot(u) > -0.2f)
                {
                    found = true;
                    if (len < best)
                    {
                        out = *p;
                        best = len;
                        idx = i;
                    }
                }
            }
        }
    }
    return found;
}
#pragma code_seg()
