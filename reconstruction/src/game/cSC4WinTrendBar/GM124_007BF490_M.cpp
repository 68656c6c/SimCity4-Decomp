#include "SC4MessageIDs.h"
struct G124Msg_007BF490 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual unsigned Id();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8();
    virtual unsigned Dest();
    virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual int Val();
};
struct G124S_007BF490 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
 virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
 virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
 virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
 virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
 virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
 virtual void M80();
};
struct G124D_007BF490 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual unsigned M20();
};
extern G124S_007BF490 *DAT_00b43cec;
extern G124D_007BF490 *DAT_00b43d5c;
struct G124L_007BF490 { int a, b, c, d; void Ctor_00912e7b(unsigned x); void Dtor_009128bf(); };
struct G124P_007BF490 { void F7bf3c0(float f); void F7beff0(float f); };
struct G124_007BF490 {
    int vptr; unsigned id;
    char pad_0x8[0xdc - 8];
    G124P_007BF490 sub;
    bool DoMessage(G124Msg_007BF490 *m);
};
#pragma code_seg(".text$007BF490")
bool G124_007BF490::DoMessage(G124Msg_007BF490 *m)
{
    unsigned t = m->Id();
    if (t == 0x89efa536) {
        if (m->Dest() == id) {
            DAT_00b43cec->M80();
            G124L_007BF490 l;
            l.Ctor_00912e7b(DAT_00b43d5c->M20());
            float f = (float)m->Val();
            ((G124P_007BF490 *)((char *)this - 0xdc))->F7bf3c0(f);
            l.Dtor_009128bf();
            return false;
        }
    } else if (t == kSC4MessageSimNewDay) {
        ((G124P_007BF490 *)((char *)this - 0xdc))->F7beff0(0.01f);
    }
    return false;
}
#pragma code_seg()
