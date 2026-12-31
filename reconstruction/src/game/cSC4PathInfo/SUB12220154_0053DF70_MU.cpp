#include "cRZRandom.h"
#include "cSC4PathInfo.h"

extern "C" double fabs(double);
#pragma intrinsic(sqrt, fabs)
__forceinline bool Coin_0053DF70()
{
    cRZRandom rnd(-1);
    return rnd.RandomUint32Uniform() < 0x7fffffff;
}
#pragma code_seg(".text$0053DF70")
const cISC4PathInfo::tPathPoints *cSC4PathInfo::GetBestPath(int32_t type, uint8_t entryEdge, uint8_t exitEdge, const cS3DVector3 &from, uint32_t *keyOut, float *lengthOut) const
{
    const tPath *result = 0;
    float best = 3.4028235e+38f;
    uint32_t mask = 0xff00ffff;
    if (entryEdge == 0xff)
        mask = 0xff0000ff;
    if (exitEdge == 0xff)
        mask &= 0xffffff00;
    uint32_t want = (((type << 16) | entryEdge) << 8 | exitEdge) & mask;
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        uint32_t key = (*it).first;
        if ((key & mask) == want)
        {
            const tPath &path = (*it).second;
            for (const cS3DVector3 *point = path.points.begin(); point != path.points.end(); ++point)
            {
                cS3DVector3 v;
                v = from - *point;
                if (!UseElevation())
                    v.y = 0.0f;
                double distance = sqrt((v.x * v.x + v.z * v.z) + v.y * v.y);
                float d = (float)distance;
                bool better = (float)distance < best;
                if (!better && (float)fabs(d - best) < 0.01f)
                    better = Coin_0053DF70();
                if (better)
                {
                    best = d;
                    result = &path;
                    if (keyOut)
                        *keyOut = key;
                    if (lengthOut)
                        *lengthOut = path.length;
                }
            }
        }
    }
    return &result->points;
}
#pragma code_seg()
