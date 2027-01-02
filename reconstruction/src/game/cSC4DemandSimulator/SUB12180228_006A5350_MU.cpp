#include <map>
#include "cISC4Demand.h"
#include "cISCPropertyHolder.h"
#include "cIGZVariant.h"

typedef unsigned int uint32_006A5350;

// cIGZVariant: GetCount at +0x10, RefUint32 at +0x19c
struct cISCProperty {
    virtual void vfn_0x00_006A5350(); virtual void vfn_0x04_006A5350(); virtual void vfn_0x08_006A5350(); virtual void vfn_0x0c_006A5350(); virtual void vfn_0x10_006A5350();
    virtual cIGZVariant *GetPropertyValue();
};

bool __cdecl FUN_005fd480_006A5350(cISCPropertyHolder *, uint32_006A5350, uint32_006A5350 *);
bool __cdecl FUN_005fd450_006A5350(cISCPropertyHolder *, uint32_006A5350, int *);
bool __cdecl FUN_005fd3c0_006A5350(cISCPropertyHolder *, uint32_006A5350, bool *);
extern uint32_006A5350 DAT_00b49020_006A5350;

struct EconomyLink_006A2840_006A5350 { uint32_006A5350 counter; uint32_006A5350 id; uint32_006A5350 key; uint32_006A5350 prop; float weight; };
typedef std::multimap<unsigned long, EconomyLink_006A2840_006A5350> LinkMap_006A5350_006A5350;

struct cSC4DemandSimulator_006A5350_006A5350 {
    char pad_0x00[0xc];
    bool initialized;
    char pad_0x0d[0x50 - 0x0d];
    std::map<uint32_006A5350, cISC4Demand *> demands;
    LinkMap_006A5350_006A5350 links;
    bool AddDemand_006A5350(uint32_006A5350 id, uint32_006A5350 type, cISC4Demand **out);
    void CreateDemandFromExemplar(uint32_006A5350 id, cISCPropertyHolder *props);
};

#pragma code_seg(".text$006A5350")
void cSC4DemandSimulator_006A5350_006A5350::CreateDemandFromExemplar(uint32_006A5350 arg, cISCPropertyHolder *props)
{
    uint32_006A5350 type;
    if (!FUN_005fd480_006A5350(props, 0x11, &type))
        type = 0x797a4e8;
    uint32_006A5350 id = arg;
    FUN_005fd480_006A5350(props, 0x21, &id);
    cISC4Demand *demand = 0;
    std::map<uint32_006A5350, cISC4Demand *>::iterator it = demands.find(id);
    bool existing = initialized;
    if (it != demands.end()) {
        demand = (*it).second;
        demand->Init();
    } else {
        AddDemand_006A5350(id, type, &demand);
        demand->Release();
        existing = false;
    }
    if (demand) {
    if (!existing) {
        int v;
        if (FUN_005fd450_006A5350(props, 0x47bb3f20, &v))
            demand->SetSupplyValue((float)v);
        int w;
        if (FUN_005fd450_006A5350(props, 0x47bb3f21, &w))
            demand->SetDemandValue((float)w);
    }
    int c;
    if (FUN_005fd450_006A5350(props, 0x47bb3f10, &c))
        demand->SetActiveDemandMin((float)c);
    int d;
    if (FUN_005fd450_006A5350(props, 0x47bb3f11, &d))
        demand->SetActiveDemandMax((float)d);

#define PCT_LOOP_006A5350(PROP, BASE) \
    if (cISCProperty *prop = props->GetProperty(PROP)) { \
        cIGZVariant *var = prop->GetPropertyValue(); \
        uint32_006A5350 *data = var->RefUint32(); \
        uint32_006A5350 count = var->GetCount(); \
        for (uint32_006A5350 i = 0; i < count; ++i) { \
            EconomyLink_006A2840_006A5350 link; \
            link.id = id; \
            link.counter = DAT_00b49020_006A5350 + BASE; \
            link.key = data[i++]; \
            link.weight = (float)data[i] * 0.01f; \
            link.prop = PROP; \
            links.insert(LinkMap_006A5350_006A5350::value_type(id, link)); \
            ++DAT_00b49020_006A5350; \
        } \
    }
#define ONE_LOOP_006A5350(PROP, BASE) \
    if (cISCProperty *prop = props->GetProperty(PROP)) { \
        cIGZVariant *var = prop->GetPropertyValue(); \
        uint32_006A5350 *data = var->RefUint32(); \
        uint32_006A5350 count = var->GetCount(); \
        for (uint32_006A5350 i = 0; i < count; ++i) { \
            EconomyLink_006A2840_006A5350 link; \
            link.counter = DAT_00b49020_006A5350 + BASE; \
            link.key = data[i]; \
            link.id = id; \
            link.prop = PROP; \
            link.weight = 1.0f; \
            links.insert(LinkMap_006A5350_006A5350::value_type(id, link)); \
        } \
    }
    PCT_LOOP_006A5350(0x47bb3f31, 10000)
    PCT_LOOP_006A5350(0x47bb3f30, 20000)
    PCT_LOOP_006A5350(0x47bb3f32, 30000)
    ONE_LOOP_006A5350(0x47bb3f41, 40000)
    ONE_LOOP_006A5350(0x47bb3f50, 50000)
    bool flag = false;
    FUN_005fd3c0_006A5350(props, 0x47bb3f60, &flag);
    demand->SetRegionUse(flag);
    }
}
#pragma code_seg()
