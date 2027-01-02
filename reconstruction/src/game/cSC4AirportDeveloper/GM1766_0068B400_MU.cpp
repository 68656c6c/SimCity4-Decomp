#include "SC4MessageIDs.h"
struct O388o_0068B400 { virtual void v0_0068B400(); virtual void AddRef(); virtual void Release(); virtual void v3(); virtual void v4(); virtual void Set(unsigned c); O388o_0068B400(); static void *operator new(unsigned n); char pad[0x28]; };
struct Q388o_0068B400 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Post(O388o_0068B400 *o, int z); };
struct I388o_0068B400 { char pad[0x20]; unsigned char type; };
struct M388o_0068B400 { int pad; int f4; I388o_0068B400 *p8; };
struct A388o_0068B400 {
    char pad[0x1c]; Q388o_0068B400 *q;
    void Sub_006e9120_0068B400(unsigned c);
    void SendAdvisorUpgradeMessage(M388o_0068B400 *m);
};
extern unsigned char DAT_00b47b5c_0068B400;
//<<
#pragma code_seg(".text$0068B400")
void A388o_0068B400::SendAdvisorUpgradeMessage(M388o_0068B400 *m)
{
    unsigned code = 0;
    switch (m->p8->type) {
    case 1: code = m->f4 ? kSC4MessageGrowSmallAirport2 : kSC4MessageGrowSmallAirport1; break;
    case 2: code = m->f4 ? kSC4MessageGrowMediumAirport2 : kSC4MessageGrowMediumAirport1; break;
    case 3: code = m->f4 ? kSC4MessageGrowLargeAirport2 : kSC4MessageGrowLargeAirport1; break;
    }
    if (DAT_00b47b5c_0068B400) {
        O388o_0068B400 *o = new O388o_0068B400;
        if (o) o->AddRef();
        o->Set(code);
        q->Post(o, 0);
        o->Release();
    } else {
        Sub_006e9120_0068B400(code);
    }
}
#pragma code_seg()
//>>
