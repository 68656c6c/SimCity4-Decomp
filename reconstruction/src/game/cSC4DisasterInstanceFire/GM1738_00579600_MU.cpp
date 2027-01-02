struct G167Msg_579600_00579600 { virtual void vfn_0x0();virtual void vfn_0x4();virtual void vfn_0x8();virtual void vfn_0xc(); virtual unsigned Id(); };
struct G167Pri_579600_00579600 { virtual void vfn_0x0();virtual void vfn_0x4();virtual void vfn_0x8();virtual void vfn_0xc(); virtual void vfn_0x10(); };
struct G167Eff_579600_00579600 { virtual void z0();virtual void z1_00579600();virtual void z2_00579600();virtual void z3_00579600();virtual void z4_00579600();virtual void z5_00579600();virtual void z6_00579600();virtual void z7_00579600();virtual void z8_00579600();virtual void z9_00579600();virtual void z10_00579600();virtual void z11_00579600();virtual void z12_00579600();virtual void z13_00579600();virtual void z14_00579600();virtual void z15_00579600();virtual void z16_00579600();virtual void z17_00579600();virtual void z18_00579600();virtual void z19_00579600();virtual void z20_00579600();virtual void z21_00579600(); virtual int Mode(); };
extern G167Eff_579600_00579600 *DAT_00b43dc4_00579600;
struct G167Ch_579600_00579600 { void A(bool f); void B(); };
#define private public
#define protected public
#include <list>
#include "SC4MessageIDs.h"
struct G167X_579600_00579600 {
    char pad[0xd0]; std::list<G167Ch_579600_00579600*> l;
    char DoMessage(G167Msg_579600_00579600 *m);
};
#pragma code_seg(".text$00579600")
char G167X_579600_00579600::DoMessage(G167Msg_579600_00579600 *m)
{
    switch (m->Id())
    {
        case kSC4MessageAnimationTick:
        case kSC4MessageSimNewHour:
        ((G167Pri_579600_00579600 *)((char *)this - 8))->vfn_0x10();
        return true;
        case kSC4MessagePostViewFilterChange:
        {
            bool f = DAT_00b43dc4_00579600->Mode() == 1;
            std::list<G167Ch_579600_00579600*>::iterator e = l.end();
            for (std::list<G167Ch_579600_00579600*>::iterator it = l.begin(); it != e; )
                (*it++)->A(f);
            return true;
        }
        case kSC4MessageViewZRChange3:
            if (!l.empty())
            {
                std::list<G167Ch_579600_00579600*>::iterator e = l.end();
                for (std::list<G167Ch_579600_00579600*>::iterator it = l.begin(); it != e; )
                    (*it++)->B();
            }
    }
    return true;
}
#pragma code_seg()
