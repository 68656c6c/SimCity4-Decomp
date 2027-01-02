#include "SC4MessageIDs.h"
struct G62n_00581910 { virtual void vfn_0x0();virtual void vfn_0x4();virtual void vfn_0x8();virtual void vfn_0xc(); virtual unsigned Id(); };
struct G62o_00581910 { char unknown_0x00[0x1d]; char a; char b; bool Fn(G62n_00581910 *o); };
#pragma code_seg(".text$00581910")
bool G62o_00581910::Fn(G62n_00581910 *o)
{
    if (o->Id() != kSC4MessageViewTChange2)
        return false;
    if (!a)
        b = 0;
    return true;
}
#pragma code_seg()
