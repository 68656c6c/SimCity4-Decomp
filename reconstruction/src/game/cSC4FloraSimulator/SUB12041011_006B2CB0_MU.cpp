#include <list>
#include <map>
#include <vector>
#include <stddef.h>
#include <new>
#include "cRZRandom.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "gzcom.h"
#include "cGZAllocatorServiceSTLAllocator.h"

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccList_006B2CB0;
struct CellPoint_006B2CB0 { int x, z; };
struct cISC4Switch_006B2CB0 { virtual void s0_006B2CB0(); virtual void s1(); virtual void s2(); virtual void s3_006B2CB0(); virtual void s4_006B2CB0(); virtual bool IsOn(); };
struct CellIterator_006B2CB0 { bool Next(int *x, int *z); void Advance(int n); };
struct PlantRecord_006B2CB0 { char pad_0xad[0x16c]; unsigned char flags; };
extern std::vector<unsigned> g_plantIDs_006B2CB0;
extern std::map<unsigned, PlantRecord_006B2CB0 *> g_plants_006B2CB0;
struct Flora_006B2CB0 {
    char pad_0xad0[0x14];
    cISC4OccupantManager *occMgr;
    char pad_0xad18[8];
    cISC4Switch_006B2CB0 *sw;
    char pad_0xad24[8];
    bool active;
    bool seeding;
    char pad_0xad2e[2];
    float maxX;
    float maxZ;
    char pad_0xad38[0x10];
    unsigned removeCount;
    unsigned seedCount;
    char pad_0xad50[4];
    CellIterator_006B2CB0 cells;
    char pad_0x55[0x88 - 0x55];
    cRZRandom rng;
    void RemovePlant_006B2CB0(cIGZUnknown *p);
    void SeedPlant_006B2CB0(unsigned id, float x, float z);
    void Update();
};
//@@block 006B2CB0
#pragma code_seg(".text$006B2CB0")
void Flora_006B2CB0::Update()
{
    if (!active)
        return;
    unsigned n = removeCount;
    OccList_006B2CB0 occs;
    while (n)
    {
        CellPoint_006B2CB0 lo;
        if (cells.Next(&lo.x, &lo.z))
        {
            lo.x *= 2;
            lo.z *= 2;
            CellPoint_006B2CB0 hi;
            hi.x = lo.x + 1;
            hi.z = lo.z + 1;
            occMgr->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occs), reinterpret_cast<const SC4Point<int32_t> *>(&lo), reinterpret_cast<SC4Point<int32_t> *>(&hi), 0x74758926, -1);
            if (!occs.empty())
            {
                for (OccList_006B2CB0::iterator it = occs.begin(); it != occs.end(); ++it)
                {
                    cISC4Occupant *o = *it;
                    if (o->IsFlagSet(1))
                    {
                        cIGZUnknown *p;
                        if (o->QueryInterface(0xc83dd057, (void **)&p))
                        {
                            RemovePlant_006B2CB0(p);
                            p->Release();
                        }
                    }
                    o->Release();
                }
                occs.clear();
            }
            n--;
        }
        else
            cells.Advance(1);
    }
    if (seeding && sw && sw->IsOn())
    {
        unsigned c = seedCount;
        while (c)
        {
            c--;
            unsigned id = g_plantIDs_006B2CB0[rng.RandomUint32Uniform(g_plantIDs_006B2CB0.size())];
            std::map<unsigned, PlantRecord_006B2CB0 *>::iterator i = g_plants_006B2CB0.find(id);
            PlantRecord_006B2CB0 *rec = i != g_plants_006B2CB0.end() ? i->second : 0;
            if (rec->flags & 1)
            {
                c++;
                continue;
            }
            float x = (float)rng.RandomUint32Uniform((unsigned)maxX);
            float z = (float)rng.RandomUint32Uniform((unsigned)maxZ);
            SeedPlant_006B2CB0(id, x, z);
        }
    }
}
#pragma code_seg()
// submitted: wave26-c; model claude-opus-5-5
