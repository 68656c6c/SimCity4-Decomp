#include "cISC4City.h"
#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

// 0x0054E410 cSC4TrafficAutomaton::CheckIntersectionDensity: walks from this automaton along at most 50 leaders with the flags 0x10 and 0x20. When more than
// two of them are free of flag 0x01, the last one of a watched type decides: false when fewer than that many fit there.
extern cISC4City *g_b43cec_0054E410;
extern const float DAT_00a84d2c_0054E410;            // 0.5f
extern const float DAT_00a9bcf8_0054E410;            // 1.5 * 2^23
extern float DAT_00a94d50_0054E410;                  // 10.0f; a literal swaps the two factors

// codegen-only: __forceinline (tested: plain inline leaves a call, 24 lines off)
__forceinline int FloorToInt_0054E410(double x)
{
    float shifted = (float)(x - DAT_00a84d2c_0054E410 + DAT_00a9bcf8_0054E410);
    int result = *reinterpret_cast<int *>(&shifted) - 0x4b400000;
    int next = result + 1;
    if (x == (double)next)
        result = next;
    return result;
}

#pragma code_seg(".text$0054E410")
bool cSC4TrafficAutomaton::CheckIntersectionDensity()
{
    bool result = true;
    uint32_t count = 0;
    cSC4TrafficAutomaton *found = 0;
    cSC4TrafficAutomaton *automaton = this;
    cSC4TrafficAutomataManager *manager = GetTrafficAutomataManager();
    if (manager)
    {
        do
        {
            if (count >= 50 || !automaton->CheckAutomataFlag(0x10) || !automaton->CheckAutomataFlag(0x20))
                break;
            if (!automaton->CheckAutomataFlag(0x01))
                ++count;
            if (automaton->AsOccupant()->GetType() == 0xc7cc75f1 || automaton->AsOccupant()->GetType() == 0x496e5783)
                found = automaton;
            automaton = static_cast<cSC4TrafficAutomaton *>(automaton->GetLeader());
        }
        while (automaton);
        if (found && count > 2)
        {
            double scale = manager->GetEdgeDensityMultiplier(GetPopulateLayer());
            cISC4NetworkOccupant *network = found->GetNetworkOccupant();
            if (network)
            {
                float weights[4][4];
                cISC4TrafficNetworkMap::TileInfo *tile = g_b43cec_0054E410->GetTrafficNetwork()->GetTileInfoByNetwork(network);
                float factor = manager->GetClockMultiplier(GetPopulateLayer());
                manager->GetEdgeDensity(network, tile, GetPopulateLayer(), factor, weights);
                uint32_t from = found->GetPathKey();
                uint32_t to = found->GetPathKey();
                double room = weights[(uint8_t)(from >> 8)][(uint8_t)to] * scale;
                room *= DAT_00a94d50_0054E410;
                if ((uint32_t)FloorToInt_0054E410(room) < count)
                    result = false;
            }
        }
    }
    return result;
}
#pragma code_seg()
