#include "SC4MessageIDs.h"
struct Msg43_0043DFD0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned ty();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual unsigned s14();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual void *s32(); };
struct Sb43_0043DFD0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void s4_0043DFD0(); };
struct G43_0043DFD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual char s18(); };
struct Tm43_0043DFD0 { char c; unsigned el(); void rs(); };
extern G43_0043DFD0 *DAT_00b43d5c_0043DFD0;
struct A043_0043DFD0 { virtual void a0_0043DFD0(); char unknown_0x04[0xc]; void upd_0043DFD0(); void bal_0043DFD0(int); };
struct S43b_0043DFD0 {
    virtual bool F(Msg43_0043DFD0 *m);
    char pad_0x4[0xb0 - 4]; int fb0; char pad_0xb4[0x270 - 0xb4]; Tm43_0043DFD0 t; char pad_0x271[0x2a8 - 0x271];
};
struct S43_0043DFD0 : A043_0043DFD0, S43b_0043DFD0, Sb43_0043DFD0 {
    bool F(Msg43_0043DFD0 *m);
};
#pragma code_seg(".text$0043DFD0")
bool S43_0043DFD0::F(Msg43_0043DFD0 *m)
{
    switch (m->ty())
    {
    case kSC4MessageAnimationTick:
        if (fb0 && DAT_00b43d5c_0043DFD0 && DAT_00b43d5c_0043DFD0->s18() && t.el() > 2)
        {
            upd_0043DFD0();
            bal_0043DFD0(1);
            t.rs();
        }
        break;
    case 0x4bc42c48:
        if (m->s32() == (Sb43_0043DFD0 *)this)
        {
            upd_0043DFD0();
            bal_0043DFD0(1);
        }
        break;
    case kSC4MessageAutomataEvent:
    {
        unsigned k = m->s14();
        if (k >= 2 && (k <= 3 || k == 5))
            s4_0043DFD0();
        break;
    }
    }
    return S43b_0043DFD0::F(m);
}
#pragma code_seg()
