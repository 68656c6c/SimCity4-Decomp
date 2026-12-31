#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
struct Info { char pad_u1[0x1c]; unsigned flags; };
struct Occ_00578BA0 { virtual char QI(unsigned, Occ_00578BA0**); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int f6(); virtual int f7();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual Occ_00578BA0* f10(); virtual Info* f11(); virtual cIGZString* f12(); };
struct BI_00578BA0 { cRZString name; __int64 val; BI_00578BA0(); };
struct BIV_00578BA0 { char pad_u2[0x10]; void push(const BI_00578BA0&); };
struct Stat_00578BA0 { int cnt; int pad; __int64 cost; };
struct G_00578BA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual char f22(); };
extern G_00578BA0* DAT_00b43cec_00578BA0;
extern __int64 DAT_00b0a1c0_00578BA0;
char GetProp_00578BA0(int, unsigned, __int64*);
struct DLayer_00578BA0 { char pad_u3[0x50]; int m50; int p54; __int64 m58; Stat_00578BA0 s0, s1, s2, s3; BIV_00578BA0 bv;
  void DoOnOccupantRemoval(Occ_00578BA0*); };
#pragma code_seg(".text$00578BA0")
void DLayer_00578BA0::DoOnOccupantRemoval(Occ_00578BA0* po)
{
    if (DAT_00b43cec_00578BA0->f22())
    {
        Occ_00578BA0* o = po->f10();
        int id = o->f6();
        __int64 val = 0;
        int type = o->f7();
        char ok = GetProp_00578BA0(id, 0x8a1c3e72, &val);
        if (type == 0x278128a0)
        {
            if (o->QI(0x87dda3a9, &po))
            {
                Info* info = po->f11();
                m50++;
                if (info->flags & 1)
                {
                    s0.cost += val;
                    s0.cnt++;
                }
                if (info->flags & 2)
                {
                    s1.cost += val;
                    s1.cnt++;
                }
                if (info->flags & 4)
                {
                    s2.cost += val;
                    s2.cnt++;
                }
                if (info->flags & 0x20)
                {
                    s3.cost += val;
                    s3.cnt++;
                }
                if (info->flags & 0x1800400)
                {
                    BI_00578BA0 bi;
                    bi.val = val;
                    static_cast<cIGZString&>(bi.name) = *po->f12();
                    bv.push(bi);
                }
                po->Release();
            }
        }
        else
        {
            if (type == (int)0xc772bf98 && !ok)
            {
                val = DAT_00b0a1c0_00578BA0;
            }
        }
        m58 += val;
    }
}
#pragma code_seg()
