#include "cISC4Occupant.h"
#include "SC4Percentage.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct cISCPropertyHolder;
struct StationInfo_006AD530 { unsigned long id; int a[3]; long funding; int b[2]; SC4Percentage pct; };
struct cISC4Station_006AD530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void SetFunding(cISCPropertyHolder* ph, const SC4Percentage& pct, unsigned long type); };
struct cISC4Mgr_006AD530 {
    V16 V4 V4 V4 virtual cISC4Station_006AD530* GetStation(unsigned long id);
    V16 V4 V1 V1 virtual bool Lookup(cISCPropertyHolder* ph, unsigned long type, StationInfo_006AD530* r);
};
struct cSC4PoliceSimulator_006AD530 {
    char unknown_0x00[0x74];
    cISC4Mgr_006AD530 *f74;
    char unknown_0x78[0x38];
    unsigned long fb0;
    bool SetStationFunding(cISC4Occupant *occ, const SC4Percentage& pct);
};
#pragma code_seg(".text$006AD530")
bool cSC4PoliceSimulator_006AD530::SetStationFunding(cISC4Occupant *occ, const SC4Percentage& pct)
{
    StationInfo_006AD530 info;
    if (!f74->Lookup(occ->AsPropertyHolder(), fb0, &info))
        return false;
    cISC4Station_006AD530* st = f74->GetStation(info.id);
    if (!st)
        return false;
    st->SetFunding(occ->AsPropertyHolder(), pct, fb0);
    return true;
}
#pragma code_seg()
