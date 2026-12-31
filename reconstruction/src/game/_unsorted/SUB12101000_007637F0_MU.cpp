#include "cRZAutoRefCount.h"
struct Eff_007637F0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
    virtual void Set(float *v, int z) = 0; };
struct Mgr1_007637F0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void A(unsigned __int64 t) = 0; virtual void B(unsigned __int64 t) = 0; };
struct Mgr_007637F0 : Mgr1_007637F0 {
    virtual void s22_007637F0(); virtual void s23_007637F0(); virtual void s24_007637F0(); virtual void s25_007637F0(); virtual void s26_007637F0(); virtual void s27_007637F0();
    virtual Eff_007637F0 *Get(unsigned id) = 0;
};
struct Ent_007637F0 { unsigned id; int p[3]; int v; int pad; unsigned __int64 t; char flag; char unknown_0x21[7]; };
extern Ent_007637F0 g_tab_007637F0[7];
extern const float K_007637F0;
struct W { char pad[0x14]; cRZAutoRefCount<Mgr_007637F0> mgr; char unknown_0x18[8]; unsigned __int64 base; void F(); };
#pragma code_seg(".text$007637F0")
void W::F()
{
    unsigned __int64 sum;
    sum = 0;
    for (int i = 0; i < 7; ++i)
    {
        Ent_007637F0 *e = &g_tab_007637F0[i];
        sum += e->t;
        if (e->flag)
        {
            Eff_007637F0 *x = mgr->Get(e->id);
            if (x)
            {
                float f = (float)e->v * K_007637F0;
                x->Set(&f, 0);
            }
        }
    }
    sum += base;
    if (mgr)
    {
        mgr->A(sum);
        mgr->B(sum * 12);
    }
}
#pragma code_seg()
