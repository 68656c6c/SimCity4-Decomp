#include "cS3DVector2.h"
#include "cISC4NetworkOccupant.h"
#include "cSC4PathInfo.h"

extern "C" double fabs(double);
#pragma intrinsic(fabs)
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct cISTETerrainGrid_0053F6C0 { V64 V16 V16 V1 virtual void CellToWorld(int, int, float*, float*); };
extern cISTETerrainGrid_0053F6C0* g_b43cec_0053F6C0;
#pragma code_seg(".text$0053F6C0")
bool cSC4PathInfo::VerifyPathEdges(cISC4NetworkOccupant *occupant)
{
    bool ok = true;
    int cx, cz;
    occupant->GetOccupiedCell(reinterpret_cast<uint32_t &>(cx), reinterpret_cast<uint32_t &>(cz));
    float wx, wz;
    g_b43cec_0053F6C0->CellToWorld(cx, cz, &wx, &wz);
    cS3DVector2 low(wx - 8.0f, wz - 8.0f);
    cS3DVector2 high(wx + 8.0f, wz + 8.0f);
    tPathMap::iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        uint32_t key = (*it).first;
        tPath &path = (*it).second;
        if ((key & 0xf0000000) == 0)
        {
            cS3DVector3 start = path.points.front();
            cS3DVector3 end = path.points.back();
            float startDist;
            switch ((unsigned char)(key >> 8))
            {
            case 0: startDist = start.x - low.x; goto checkStart;
            case 1: startDist = start.z - low.y; goto checkStart;
            case 2: startDist = start.x - high.x; goto checkStart;
            case 3: startDist = start.z - high.y; goto checkStart;
            checkStart: if (!((float)fabs(startDist) < 1.0f)) { path.flags |= 2; ok = false; }
            }
            float endDist;
            switch ((unsigned char)key)
            {
            case 0: endDist = end.x - low.x; goto checkEnd;
            case 1: endDist = end.z - low.y; goto checkEnd;
            case 2: endDist = end.x - high.x; goto checkEnd;
            case 3: endDist = end.z - high.y; goto checkEnd;
            checkEnd: if (!((float)fabs(endDist) < 1.0f)) { path.flags |= 2; ok = false; }
            }
        }
    }
    return ok;
}
#pragma code_seg()
