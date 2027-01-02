#include "cISC4City.h"
#include "cSC4TrafficAutomaton.h"

// 0x0054E410 cSC4TrafficAutomaton::CheckIntersectionDensity: walks from this automaton along at most 50 leaders with the flags 0x10 and 0x20. When more than
// two of them are free of flag 0x01, the last one of a watched type decides: false when fewer than that many fit there.
class cSC4TrafficAutomataManager
{
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
    virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
    virtual void vfn_0xa0(); virtual void vfn_0xa4();
    virtual float GetClockMultiplier(int32_t populateLayer);                // +0xa8
    virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
    virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc(); virtual void vfn_0xd0();
    virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc(); virtual void vfn_0xe0(); virtual void vfn_0xe4();
    virtual void vfn_0xe8(); virtual void vfn_0xec(); virtual void vfn_0xf0(); virtual void vfn_0xf4(); virtual void vfn_0xf8();
    virtual void vfn_0xfc(); virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10c();
    virtual void vfn_0x110(); virtual void vfn_0x114(); virtual void vfn_0x118(); virtual void vfn_0x11c();
    virtual void GetEdgeDensity(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t populateLayer, float factor, float (*weights)[4]);   // +0x120
    virtual void vfn_0x124(); virtual void vfn_0x128();
    virtual double GetEdgeDensityMultiplier(int32_t populateLayer);         // +0x12c
};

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
