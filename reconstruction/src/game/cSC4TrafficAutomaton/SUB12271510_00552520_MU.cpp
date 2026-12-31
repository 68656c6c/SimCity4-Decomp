#include <deque>
#include <vector>
#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficNetworkMap.h"
#include "cISC4PathInfo.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct tLookaheadNode_00552520 {
    cISC4NetworkOccupant *occupant;
    unsigned char exitEdge;     // +4
    unsigned char entryEdge;    // +5
    unsigned char unused_0x6;
    unsigned char pathType;     // +7, low four bits
    int field_0x8;
};
typedef std::deque<tLookaheadNode_00552520> TrafficPath_00552520;
extern cISC4TrafficNetworkMap *DAT_00b43d54_00552520;
extern float g_crowdingWeight_b21d2c_00552520;
struct cSC4TrafficAutomaton_00552520 {
    V16 V4 V4 V4 V1 V1 V1
    virtual bool CheckAutomataFlag_00552520(int flag);                                                // +0x7c
    V64 V64 V4 V4 V1
    virtual bool ChooseBestPath(TrafficPath_00552520::iterator step, const cS3DVector3 &point,        // +0x2a4
        uint32_t &bestKey, float &bestDistance);
    char pad_0x004[0x200];
    TrafficPath_00552520 path;                                                                        // +0x204
};
#pragma code_seg(".text$00552520")
bool cSC4TrafficAutomaton_00552520::ChooseBestPath(TrafficPath_00552520::iterator step, const cS3DVector3 &point, uint32_t &bestKey, float &bestDistance)
{
    int pathType = step->pathType & 0xf;
    unsigned char entry = step->entryEdge;
    bool found = false;
    unsigned char exit = step->exitEdge;
    cISC4PathInfo *paths = step->occupant->GetPathInfo();
    float radius = CheckAutomataFlag_00552520(0x40) ? 32.0f : 4.0f;
    std::vector<uint32_t> keys = paths->GetPathsNearStartPoint(pathType, point, entry, exit, radius);
    if (keys.begin() != keys.end())
    {
        if (keys.size() == 1)
        {
            uint32_t key = keys[0];
            bestKey = key;
            cS3DVector3 offset = paths->GetPath(key, 0)->front() - point;
            bestDistance = (float)sqrt(offset.x * offset.x + offset.z * offset.z + offset.y * offset.y);
            found = true;
        }
        else
        {
            bestDistance = 3.4028235e+38f;
            bestKey = 0;
            for (std::vector<uint32_t>::iterator it = keys.begin(); it != keys.end(); ++it)
            {
                uint32_t key = *it;
                const cISC4PathInfo::tPathPoints *candidate = paths->GetPath(key, 0);
                float distance = (candidate->front() - point).Length();
                TrafficPath_00552520::iterator next = step;
                if (next != path.end() && ++next != path.end())
                {
                    uint32_t nextKey;
                    float nextDistance;
                    if (!ChooseBestPath(next, candidate->back(), nextKey, nextDistance))
                        continue;
                    distance += nextDistance;
                }
                cISC4TrafficNetworkMap *network = DAT_00b43d54_00552520;
                cISC4NetworkOccupant *occupant = step->occupant;
                float cost = network->GetAutomataCountForLane(occupant, key) * g_crowdingWeight_b21d2c_00552520 + distance;
                if (cost >= 0.0f && cost < bestDistance)
                {
                    bestDistance = cost;
                    bestKey = key;
                    found = true;
                }
            }
        }
    }
    return found;
}
#pragma code_seg()
