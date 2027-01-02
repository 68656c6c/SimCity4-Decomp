#include "SC4MessageIDs.h"
template <class T> struct W_prmw_005EE580 { T v; W_prmw_005EE580() {} W_prmw_005EE580(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_005EE580 &operator=(T x) { v = x; return *this; } };
struct IMsg_005EE580 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual unsigned GetData(); };
struct IEff_005EE580 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void Stop(int h); virtual void vfn_0x40(); virtual void SetT(int h, float t); };
struct ISub_005EE580 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Add(); virtual bool Ok(); };
struct PropOcc_005EE580 { bool PlaceInOccupantManager(int a); };
struct Decal_005EE580 {
    char pad_u1[0x33]; W_prmw_005EE580<unsigned char> b33; char pad_0x34[0x64 - 0x34]; int i64; char pad_0x68[0x80 - 0x68];
    float f80, f84, f88, f8c; char b90; char pad_0x91[3]; IEff_005EE580 *p94;
    bool DoMessage(IMsg_005EE580 *m);
};
#pragma code_seg(".text$005EE580")
bool Decal_005EE580::DoMessage(IMsg_005EE580 *m)
{
    if (m->GetType() != kSC4MessageAnimationTick)
    {
        return false;
    }
    float t;
    *(unsigned *)&t = m->GetData();
    int h = i64;
    if (h != -1)
    {
        if ((b33 & 2))
        {
            if (f8c != 0.0f)
            {
                t = t * f8c * 0.001f + f84;
                f84 = t;
                if ((t - f88) * f8c >= 0.0f)
                {
                    switch (b90)
                    {
                        case 0:
                        p94->SetT(h, f80);
                        return true;
                        case 1:
                        {
                            p94->Stop(h);
                            IEff_005EE580 *p = p94;
                            if (p)
                            {
                                p94 = 0;
                                p->Release();
                            }
                            i64 = -1;
                            return true;
                        }
                        case 2:
                        {
                            ISub_005EE580 *s = (ISub_005EE580 *)((char *)this + 4);
                            if (s->Ok())
                            {
                                ((PropOcc_005EE580 *)((char *)this - 4))->PlaceInOccupantManager(0);
                                s->Add();
                                return true;
                            }
                            break;
                        }
                    }
                }
                else
                {
                    f80 = t;
                    p94->SetT(h, t);
                }
            }
        }
    }
    return true;
}
#pragma code_seg()
