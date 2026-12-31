// 005479F0: FP1 by-value V3 negation passed by address
#include "cS3DVector3.h"
#define D4_005479F0(p) virtual void p##a(); virtual void p##b(); virtual void p##c(); virtual void p##d();
#define D16_005479F0(p) D4_005479F0(p##a) D4_005479F0(p##b) D4_005479F0(p##c) D4_005479F0(p##d)
struct Z547_005479F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void add();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void e0_005479F0(); virtual void e1_005479F0();
    virtual int s26();
};
struct G547_005479F0 { char unknown_0x00[0x54]; cS3DVector3 pos; };
extern G547_005479F0* g_p547_005479F0;
struct C547_005479F0 {
    D16_005479F0(a)
    virtual void s16_005479F0(int, cS3DVector3*);
    D16_005479F0(b) D16_005479F0(c) D16_005479F0(d) D4_005479F0(e) virtual void f0_005479F0(); virtual void f1(); virtual void f2();
    virtual void s72_005479F0(int, int);
    char pad_0x4[0x270 - 4]; Z547_005479F0* z;
    void m509660_005479F0(int, int);
    void F(int a, int b);
};
#pragma code_seg(".text$005479F0")
void C547_005479F0::F(int a, int b)
{
    m509660_005479F0(a, b);
    if (z->s26() == 1)
    {
        cS3DVector3 L = -g_p547_005479F0->pos;
        s16_005479F0(0, &L);
        return;
    }
    s72_005479F0(0, 0);
}
#pragma code_seg()
