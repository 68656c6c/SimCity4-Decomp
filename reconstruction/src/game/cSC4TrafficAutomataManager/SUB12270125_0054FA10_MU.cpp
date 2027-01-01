#include <list>
#include "cSC4TrafficAutomaton.h"

extern float gAutomataDensity_0054FA10;                                   // 0xB21D00
extern float DAT_00b2293c_0054FA10;                                   // 0xB2293C
class cSC4TrafficAutomataManager_0054FA10
{
public:
    virtual void vfn_0x00_0054FA10(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28_0054FA10(); virtual void vfn_0x2c_0054FA10(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38_0054FA10();
    virtual cSC4TrafficAutomaton *CreateAutomaton_0054FA10(int flags, const cS3DVector3 &position, int, int model, int, int, int);   // +0x3C
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48_0054FA10(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54_0054FA10(); virtual void vfn_0x58_0054FA10(); virtual void vfn_0x5c_0054FA10(); virtual void vfn_0x60_0054FA10(); virtual void vfn_0x64_0054FA10();
    virtual void vfn_0x68_0054FA10();
    virtual int ChooseExemplarByCrimeType_0054FA10(int group, int wealth, int kind);      // +0x6C
    virtual void vfn_0x70_0054FA10(); virtual void vfn_0x74_0054FA10(); virtual void vfn_0x78_0054FA10(); virtual void vfn_0x7c_0054FA10(); virtual void vfn_0x80_0054FA10();
    virtual void vfn_0x84_0054FA10(); virtual void vfn_0x88_0054FA10(); virtual void vfn_0x8c_0054FA10(); virtual void vfn_0x90_0054FA10(); virtual void vfn_0x94_0054FA10();
    virtual void vfn_0x98_0054FA10(); virtual void vfn_0x9c_0054FA10(); virtual void vfn_0xa0_0054FA10(); virtual void vfn_0xa4_0054FA10(); virtual void vfn_0xa8_0054FA10();
    virtual void vfn_0xac_0054FA10(); virtual void vfn_0xb0_0054FA10(); virtual void vfn_0xb4_0054FA10(); virtual void vfn_0xb8_0054FA10(); virtual void vfn_0xbc_0054FA10();
    virtual void vfn_0xc0_0054FA10(); virtual void vfn_0xc4_0054FA10(); virtual void vfn_0xc8_0054FA10(); virtual void vfn_0xcc_0054FA10(); virtual void vfn_0xd0_0054FA10();
    virtual void vfn_0xd4_0054FA10(); virtual void vfn_0xd8_0054FA10(); virtual void vfn_0xdc_0054FA10(); virtual void vfn_0xe0_0054FA10(); virtual void vfn_0xe4_0054FA10();
    virtual void vfn_0xe8_0054FA10(); virtual void vfn_0xec_0054FA10(); virtual void vfn_0xf0_0054FA10(); virtual void vfn_0xf4_0054FA10(); virtual void vfn_0xf8_0054FA10();
    virtual void vfn_0xfc_0054FA10(); virtual void vfn_0x100_0054FA10(); virtual void vfn_0x104_0054FA10(); virtual void vfn_0x108_0054FA10(); virtual void vfn_0x10c_0054FA10();
    virtual void vfn_0x110_0054FA10(); virtual void vfn_0x114_0054FA10(); virtual void vfn_0x118_0054FA10(); virtual void vfn_0x11c_0054FA10(); virtual void vfn_0x120_0054FA10();
    virtual void vfn_0x124_0054FA10(); virtual void vfn_0x128_0054FA10(); virtual void vfn_0x12c_0054FA10(); virtual void vfn_0x130_0054FA10(); virtual void vfn_0x134_0054FA10();
    virtual void vfn_0x138_0054FA10(); virtual void vfn_0x13c_0054FA10(); virtual void vfn_0x140_0054FA10(); virtual void vfn_0x144_0054FA10(); virtual void vfn_0x148_0054FA10();
    virtual void vfn_0x14c_0054FA10(); virtual void vfn_0x150_0054FA10(); virtual void vfn_0x154_0054FA10(); virtual void vfn_0x158_0054FA10(); virtual void vfn_0x15c_0054FA10();
    virtual void vfn_0x160_0054FA10();
    virtual bool PopulateNetworkOccupantForCrimeLayer(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *cell, float scale, unsigned crime, int wealth);   // +0x164
    bool AddAutomaton_0054FA10(cSC4TrafficAutomaton *automaton);          // 0x54D150

    char pad_0x004[0x50 - 4];
    char random[0xa44 - 0x50];                                   // +0x50
    int modelGroup;                                              // +0xA44
    char pad_0xa48[0xa8c - 0xa48];
    int crimePathType;                                           // +0xA8C
    char pad_0xa90[0xaa4 - 0xa90];
    float crimeDensity;                                          // +0xAA4
};
#pragma code_seg(".text$0054FA10")
bool cSC4TrafficAutomataManager_0054FA10::PopulateNetworkOccupantForCrimeLayer(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *cell, float scale, unsigned crime, int wealth)
{
    bool populated = false;
    SC4Rect<int32_t> bounds;
    occupant->AsOccupant()->GetBoundingCityCells(bounds);
    float wanted = crime * crimeDensity * gAutomataDensity_0054FA10 * scale;
    float count = 0.0f;
    for (std::list<cSC4TrafficAutomaton *>::iterator it = cell->automata.begin(); it != cell->automata.end(); ++it)
    {
        cSC4TrafficAutomaton *automaton = *it;
        if (automaton->populateLayer == 8)
        {
            count += 1.0f;
            if (count > wanted + 1.0f)
                automaton->Remove(false);
        }
    }
    if (count < wanted)
    {
        cISC4PathInfo *paths = occupant->GetPathInfo();
        if (paths)
        {
            uint32_t index;
            const cISC4PathInfo::tPathPoints *path = paths->GetRandomPathWildcard(crimePathType, 0xff, 0xff, reinterpret_cast<cRZRandomSuper *>(random), &index, 0);
            if (path)
            {
                cS3DVector3 position(DAT_00b2293c_0054FA10, DAT_00b2293c_0054FA10, DAT_00b2293c_0054FA10);
                paths->GetRandomPathPoint(index, position);
                int model = ChooseExemplarByCrimeType_0054FA10(modelGroup, wealth, 8);
                if (!model)
                    model = ChooseExemplarByCrimeType_0054FA10(modelGroup, 1, 8);
                if (model)
                {
                    cSC4TrafficAutomaton *automaton = CreateAutomaton_0054FA10(0x4102, position, 2, model + 0x10, 0, 0, 0);
                    if (automaton && AddAutomaton_0054FA10(automaton))
                    {
                        automaton->SetPopulateLayer(8);
                        automaton->SetPath(occupant, index, path, true);
                        populated = true;
                    }
                }
            }
        }
    }
    return populated;
}
#pragma code_seg()
