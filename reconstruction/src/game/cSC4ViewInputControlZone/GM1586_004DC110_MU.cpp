#include "SC4MessageIDs.h"
struct G156M_004DC110_004DC110 {
    virtual void d0_004DC110();
    virtual void d1_004DC110();
    virtual void d2_004DC110();
    virtual void d3_004DC110();
    virtual unsigned Type();
    virtual void d5_004DC110();
    virtual void d6_004DC110();
    virtual void d7_004DC110();
    virtual void d8_004DC110();
    virtual void d9_004DC110();
    virtual void d10_004DC110();
    virtual void d11_004DC110();
    virtual void d12_004DC110();
    virtual void d13_004DC110();
    virtual void d14_004DC110();
    virtual void d15();
    virtual void d16();
    virtual void d17_004DC110();
    virtual void d18_004DC110();
    virtual int Val();
};
struct G156S_004DC110_004DC110 {
    virtual void d0_004DC110();
    virtual void d1_004DC110();
    virtual void d2_004DC110();
    virtual void d3_004DC110();
    virtual void d4_004DC110();
    virtual void d5_004DC110();
    virtual void d6_004DC110();
    virtual void d7_004DC110();
    virtual void d8_004DC110();
    virtual void d9_004DC110();
    virtual void d10_004DC110();
    virtual void d11_004DC110();
    virtual void d12_004DC110();
    virtual void d13_004DC110();
    virtual void d14_004DC110();
    virtual void d15();
    virtual void d16();
    virtual void d17_004DC110();
    virtual void d18_004DC110();
    virtual void d19_004DC110();
    virtual bool Chk();
};
struct G156B_004DC110_004DC110 { void Set(bool b); };
struct G156X_004DC110_004DC110 { void Upd(); };
struct G156T2_004DC110_004DC110 {
    char unknown_0x00[4];
    G156S_004DC110_004DC110 *s;
    char pad_0x8[0x18 - 8];
    char f18;
    char pad_0x19[0x2c - 0x19];
    float f2c;
    bool F(G156M_004DC110_004DC110 *m);
};
#pragma code_seg(".text$004DC110")
bool G156T2_004DC110_004DC110::F(G156M_004DC110_004DC110 *m)
{
    if (!*((char *)this - 0x24)) return false;
    unsigned t = m->Type();
    switch (t) {
    case kSC4MessageAnimationTick: {
        int v = m->Val();
        f2c += *(float *)&v;
        ((G156X_004DC110_004DC110 *)((char *)this - 0x28))->Upd();
    break; }
    case kSC4MessageToggleTerrainGridDisplay:
        ((G156B_004DC110_004DC110 *)((char *)this + 0x68))->Set(!s->Chk() && !f18);
    break;
    }
    return true;
}
#pragma code_seg()


