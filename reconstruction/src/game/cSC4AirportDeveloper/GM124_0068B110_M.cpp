#include "SC4MessageIDs.h"
struct G124S_0068B110 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void Rem(void *p, unsigned id); };
struct G124O_0068B110 { virtual void a0(); virtual void a1(); virtual void Release(); };
struct G124B_0068B110 { bool Fin_006E9F60(); };
struct G124_0068B110 {
    char unknown_0x00[4];
    G124B_0068B110 base;
    char pad_0x5[0x11 - 5];
    char on;
    char pad_0x12[0x20 - 0x12];
    G124S_0068B110 *srv;
    char pad_0x24[0x34 - 0x24];
    G124O_0068B110 *obj;
    bool Shutdown();
};
#pragma code_seg(".text$0068B110")
bool G124_0068B110::Shutdown()
{
    bool r = true;
    if (on) {
    void *k = (char *)this + 8;
    srv->Rem(k, kSC4MessageGrowSmallAirport1);
    srv->Rem(k, kSC4MessageGrowSmallAirport2);
    srv->Rem(k, kSC4MessageGrowMediumAirport1);
    srv->Rem(k, kSC4MessageGrowMediumAirport2);
    srv->Rem(k, kSC4MessageGrowLargeAirport1);
    srv->Rem(k, kSC4MessageGrowLargeAirport2);
    r = base.Fin_006E9F60();
    if (obj) {
        obj->Release();
        obj = 0;
    }
    }
    return r;
}
#pragma code_seg()
