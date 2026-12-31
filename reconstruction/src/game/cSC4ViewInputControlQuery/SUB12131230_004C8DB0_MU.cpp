#include "cISC4Occupant.h"
#include "SC4Percentage.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct cISCPropertyHolder;
struct InfoDB0_004C8DB0 { int a[4]; __int64 cost; int x; SC4Percentage pct; };
struct cRate_004C8DB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual float *Get(); };
struct cISC4Mgr_004C8DB0 { V16 V4 V4 V4 virtual cRate_004C8DB0 *Rate(int id); V16 V4 V1 V1 virtual bool Lookup(cISCPropertyHolder *ph, unsigned long type, InfoDB0_004C8DB0 *r); };
extern cISC4Mgr_004C8DB0 *DAT_00b43d64_004C8DB0;
bool G222Set_004c6d50_004C8DB0(int a1, int a2, __int64 v);   // 0x004C6D50
#pragma code_seg(".text$004C8DB0")
bool G222F_004C8DB0_004C8DB0(int a1, int a2, bool a3, cISC4Occupant *p)
{
    if (a3) {
        InfoDB0_004C8DB0 info;
        cISC4Mgr_004C8DB0 *m = DAT_00b43d64_004C8DB0;
        m->Lookup(p->AsPropertyHolder(), 0xaa59670c, &info);
        float f = *DAT_00b43d64_004C8DB0->Rate(info.a[0])->Get();
        return G222Set_004c6d50_004C8DB0(a1, a2, (__int64)(info.cost * f));
    }
    return true;
}
#pragma code_seg()
