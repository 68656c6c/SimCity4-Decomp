#include "SC4MessageIDs.h"
struct G220_R_004A2370 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct G220_N_004A2370 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Reg(void *p, unsigned id); };
struct G220_M_004A2370 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void Done(unsigned id); };
extern char DAT_00b43ccc[];
extern char DAT_00b43cb0[];
struct G220_S_004A2370 {
    void *vp; char unknown_0x04[8]; char flag; char unknown_0x0d[3];
    int a; G220_R_004A2370 *f14, *f18, *f1c, *f20, *f24;
    bool Shutdown();
};
#pragma code_seg(".text$004A2370")
bool G220_S_004A2370::Shutdown()
{
    if (flag) {
        flag = 0;
        if (f24) { f24->Release(); f24 = 0; }
        if (f20) { f20->Release(); f20 = 0; }
        if (f1c) { f1c->Release(); f1c = 0; }
        if (f18) { f18->Release(); f18 = 0; }
        if (f14) { f14->Release(); f14 = 0; }
        G220_N_004A2370 *n = *(G220_N_004A2370 **)DAT_00b43ccc;
        if (n) {
            n->Reg(&vp + 1, kSC4MessageViewZRChange3);
            n->Reg(&vp + 1, kSC4MessagePostViewFilterChange);
            n->Reg(&vp + 1, kSC4MessagePostCityInit);
            n->Reg(&vp + 1, 0xbeaf1a2);
        }
        (*(G220_M_004A2370 **)DAT_00b43cb0)->Done(0xbeaf1a2);
    }
    return true;
}
#pragma code_seg()
