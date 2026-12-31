#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Curve8710_006F85F0 { int d[8]; float GetOutputValue(float); };
struct PH_006F85F0;
#include "SC4Percentage.h"

struct StationInfo_006F85F0 { float x; int pad[6]; SC4Percentage pct; };
struct Occ8710_006F85F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual PH_006F85F0* AsPropertyHolder(); };
struct Chk8710_006F85F0 { V16 V16 V16 V1 V1 V1 virtual bool Lookup(PH_006F85F0*, unsigned, StationInfo_006F85F0*); };
struct Info8710_006F85F0 { float a; StationInfo_006F85F0 s; Info8710_006F85F0() : a(0) {} };
struct cSC4ResidentialSimulator_006F85F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void GetOccupantFundingPercentages_006F85F0(Occ8710_006F85F0*, SC4Percentage*, Info8710_006F85F0*, bool);
    char pad_u1[0xcc]; Chk8710_006F85F0* md0; char pad_u2[8]; float mdc; char pad_u3[8];
    Curve8710_006F85F0 ce8; Curve8710_006F85F0 c108; char pad_u4[0x14]; float m13c; char pad_u5[8];
    Curve8710_006F85F0 c148; Curve8710_006F85F0 c168;
    SC4Percentage GetBaseStaffEfficiency(Occ8710_006F85F0* occ, bool school);
};
#pragma code_seg(".text$006F85F0")
SC4Percentage cSC4ResidentialSimulator_006F85F0::GetBaseStaffEfficiency(Occ8710_006F85F0* occ, bool school)
{
    SC4Percentage pct;
    Info8710_006F85F0 info;
    GetOccupantFundingPercentages_006F85F0(occ, &pct, &info, school);
    SC4Percentage r = pct;
    if (school) {
        if (md0->Lookup(occ->AsPropertyHolder(), 0xea5654b6, &info.s))
        {
            float x = c148.GetOutputValue(pct.value * 100.0f);
            r.value = x * 0.01f;
        }
    } else {
        if (md0->Lookup(occ->AsPropertyHolder(), 0xca565486, &info.s))
        {
            float x = ce8.GetOutputValue(pct.value * 100.0f);
            r.value = x * 0.01f;
        }
    }
    return r;
}
#pragma code_seg()
