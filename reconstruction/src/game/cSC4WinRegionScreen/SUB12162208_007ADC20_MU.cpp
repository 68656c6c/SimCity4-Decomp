#include <string>
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include "cRZString.h"
class cIGZUnknownRef_007ADC20 {
public:
    virtual void vfn_0x00_007ADC20();
    virtual void AddRef();      // +0x04
    virtual void Release();     // +0x08
};
// TODO(layout): regional city interface, only the slot used here
class cISC4RegionalCity_007ADC20 : public cIGZUnknownRef_007ADC20 {
public:
    virtual void vfn_0x0c_007ADC20(); virtual void vfn_0x10_007ADC20(); virtual void vfn_0x14_007ADC20(); virtual void vfn_0x18_007ADC20();
    virtual void vfn_0x1c_007ADC20(); virtual void vfn_0x20(); virtual void vfn_0x24_007ADC20(); virtual void vfn_0x28_007ADC20();
    virtual void vfn_0x2c_007ADC20(); virtual void vfn_0x30_007ADC20(); virtual void vfn_0x34_007ADC20(); virtual void vfn_0x38_007ADC20();
    virtual void vfn_0x3c_007ADC20(); virtual void vfn_0x40_007ADC20(); virtual void vfn_0x44_007ADC20(); virtual void vfn_0x48_007ADC20();
    virtual void vfn_0x4c_007ADC20(); virtual void vfn_0x50_007ADC20(); virtual void vfn_0x54_007ADC20(); virtual void vfn_0x58_007ADC20();
    virtual void vfn_0x5c_007ADC20(); virtual void vfn_0x60_007ADC20(); virtual void vfn_0x64_007ADC20(); virtual void vfn_0x68_007ADC20();
    virtual void vfn_0x6c_007ADC20(); virtual void vfn_0x70_007ADC20(); virtual void vfn_0x74_007ADC20(); virtual void vfn_0x78_007ADC20();
    virtual void GetCitySaveFilePath(cRZString &name);   // +0x7c
};
struct cRegionalCityRef_007ADC20 { cISC4RegionalCity_007ADC20 *city; };
class cIGZView3D_007ADC20 { public:
    virtual void vfn_0x00_007ADC20(); virtual void vfn_0x04_007ADC20(); virtual void vfn_0x08_007ADC20(); virtual void vfn_0x0c_007ADC20();
    virtual void vfn_0x10_007ADC20(); virtual void vfn_0x14_007ADC20(); virtual void vfn_0x18_007ADC20(); virtual void vfn_0x1c_007ADC20();
    virtual void vfn_0x20();
};
struct cLaunchState_007ADC20 { char pad_0x0[0x200]; cIGZUnknownRef_007ADC20 *pending; };   // TODO(layout)
class cISC4AppRegion_007ADC20 { public:
    virtual void vfn_0x00_007ADC20(); virtual void vfn_0x04_007ADC20(); virtual void vfn_0x08_007ADC20(); virtual void vfn_0x0c_007ADC20();
    virtual void vfn_0x10_007ADC20(); virtual void vfn_0x14_007ADC20();
    virtual bool LoadCity(cRegionalCityRef_007ADC20 &city);   // +0x18
    virtual void vfn_0x1c_007ADC20(); virtual void vfn_0x20(); virtual void vfn_0x24_007ADC20(); virtual void vfn_0x28_007ADC20();
    virtual void vfn_0x2c_007ADC20(); virtual void vfn_0x30_007ADC20();
    virtual bool LoadCityByName(cRZString &name, cRegionalCityRef_007ADC20 &city);   // +0x34
    virtual void vfn_0x38_007ADC20(); virtual void vfn_0x3c_007ADC20(); virtual void vfn_0x40_007ADC20(); virtual void vfn_0x44_007ADC20();
    virtual void vfn_0x48_007ADC20(); virtual void vfn_0x4c_007ADC20(); virtual void vfn_0x50_007ADC20(); virtual void vfn_0x54_007ADC20();
    virtual void vfn_0x58_007ADC20(); virtual void vfn_0x5c_007ADC20(); virtual void vfn_0x60_007ADC20(); virtual void vfn_0x64_007ADC20();
    virtual void vfn_0x68_007ADC20(); virtual void vfn_0x6c_007ADC20(); virtual void vfn_0x70_007ADC20(); virtual void vfn_0x74_007ADC20();
    virtual void vfn_0x78_007ADC20(); virtual void vfn_0x7c_007ADC20(); virtual void vfn_0x80_007ADC20(); virtual void vfn_0x84_007ADC20();
    virtual cIGZView3D_007ADC20 *GetView();   // +0x88
    virtual void vfn_0x8c_007ADC20(); virtual void vfn_0x90_007ADC20(); virtual void vfn_0x94_007ADC20(); virtual void vfn_0x98_007ADC20();
    virtual cLaunchState_007ADC20 *GetLaunchState();   // +0x9c
};
extern cISC4AppRegion_007ADC20 *DAT_00b43c94_007ADC20;
class cSC4WinRegionScreen_007ADC20 : public cIGZUnknownRef_007ADC20 {
public:
    void SetUserPreferencesToCurrentPosition_007ADC20();   // 0x007AC2D0
    bool LaunchRegionalCity(cRegionalCityRef_007ADC20 &city);
};
// AddRefs on construction, Releases on destruction (codegen: fixes cRZString store scheduling)
struct CityRef_007ADC20 {
    cISC4RegionalCity_007ADC20 *p;
    CityRef_007ADC20(cISC4RegionalCity_007ADC20 *c) : p(c) { if (p) p->AddRef(); }
    ~CityRef_007ADC20() { p->Release(); }
};
#pragma code_seg(".text$007ADC20")

bool cSC4WinRegionScreen_007ADC20::LaunchRegionalCity(cRegionalCityRef_007ADC20 &city)
{
    AddRef();
    SetUserPreferencesToCurrentPosition_007ADC20();
    cISC4AppRegion_007ADC20 *app = DAT_00b43c94_007ADC20;
    DAT_00b43c94_007ADC20->GetView()->vfn_0x20();
    CityRef_007ADC20 regionCity_007ADC20(city.city);
    bool result;
    cRZString name;
    regionCity_007ADC20.p->GetCitySaveFilePath(name);
    if (!name.empty() && app->LoadCityByName(name, city))
        result = true;
    else
    {
        cIGZUnknownRef_007ADC20 **pending = &app->GetLaunchState()->pending;
        cIGZUnknownRef_007ADC20 *old = *pending;
        if (old) { *pending = 0; old->Release(); }
        result = app->LoadCity(city);
    }
    Release();
    return result;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
