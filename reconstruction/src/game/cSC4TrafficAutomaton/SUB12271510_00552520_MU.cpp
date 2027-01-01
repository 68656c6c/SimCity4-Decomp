#include <deque>
#include <vector>
#include <math.h>
#pragma intrinsic(sqrt)
#include "cSC4TrafficAutomaton.h"
extern cISC4TrafficNetworkMap *DAT_00b43d54_00552520;
extern float g_crowdingWeight_b21d2c_00552520;
#pragma code_seg(".text$00552520")
bool cSC4TrafficAutomaton::ChooseBestPath(std::deque<tLookaheadNode>::iterator node, const cS3DVector3 &point, uint32_t &bestKey, float &bestDistance)
{
    int32_t pathType = (uint8_t)(node->pathKey >> 24) & 0xf;
    uint8_t entry = (uint8_t)((node->pathKey >> 8) & 0xff);
    bool found = false;
    uint8_t exit = (uint8_t)(node->pathKey & 0xff);
    cISC4PathInfo *paths = node->occupant->GetPathInfo();
    float searchRadius = CheckAutomataFlag(0x40) ? 32.0f : 4.0f;
    std::vector<uint32_t> keys = paths->GetPathsNearStartPoint(pathType, point, entry, exit, searchRadius);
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
                std::deque<tLookaheadNode>::iterator next = node;
                if (next != lookahead.end() && ++next != lookahead.end())
                {
                    uint32_t nextKey;
                    float nextDistance;
                    if (!ChooseBestPath(next, candidate->back(), nextKey, nextDistance))
                        continue;
                    distance += nextDistance;
                }
                cISC4TrafficNetworkMap *network = DAT_00b43d54_00552520;
                cISC4NetworkOccupant *occupant = node->occupant;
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
