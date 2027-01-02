#include "SC4MessageIDs.h"
struct G119_O_0068FE10 {
    virtual void a0();
    virtual void AddRef();
    virtual void Release();
    virtual void a3();
    virtual void a4();
    virtual void M14(unsigned v);
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void M30(void *o);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void M84(void *o);
};
struct G119_L_0068FE10 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void M10(G119_O_0068FE10 *o, int x); };
struct G119_O_0068FE10;
struct G119_M_0068FE10 { G119_O_0068FE10 *Ctor_009134D6(); };
void *__cdecl G119_New_009133DA(unsigned n);
struct G119_B_0068FE10 {
    char unknown_0x00[0x1c]; G119_L_0068FE10 *l;
    void Reset();
};
#pragma code_seg(".text$0068FE10")
void G119_B_0068FE10::Reset()
{
    if (l) {
        void *m = G119_New_009133DA(0x2c);
        G119_O_0068FE10 *o = m ? ((G119_M_0068FE10 *)m)->Ctor_009134D6() : 0;
        o->AddRef();
        o->M14(kSC4MessageFundsChanged);
        o->M30(this);
        o->M84(this);
        l->M10(o, 0);
        o->Release();
    }
}
#pragma code_seg()
