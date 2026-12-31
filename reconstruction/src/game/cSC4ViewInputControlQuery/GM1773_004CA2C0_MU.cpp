#include "cRZString.h"
struct Str_004CA2C0_004CA2C0 : cRZString {
    int a, b, c;
    Str_004CA2C0_004CA2C0();
    Str_004CA2C0_004CA2C0(unsigned id, unsigned grp, int x);
    Str_004CA2C0_004CA2C0 *Assign(Str_004CA2C0_004CA2C0 *o);
};
struct Out_004CA2C0_004CA2C0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void V2(); virtual void vfn_0x0c(); virtual void V4(Str_004CA2C0_004CA2C0 *); };
struct Q_004CA2C0_004CA2C0 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void c0();
    virtual bool V37(void *, unsigned, Out_004CA2C0_004CA2C0 **); };
struct G_004CA2C0_004CA2C0 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void bP0(); virtual void bP1(); virtual void bP2(); virtual void bP3();
    virtual void bQ0(); virtual void bQ1(); virtual void bQ2(); virtual void bQ3();
    virtual void c0(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual bool V31(void *); };
#pragma code_seg(".text$004CA2C0")
char __cdecl F_004CA2C0_004CA2C0(Q_004CA2C0_004CA2C0 *p1, void *p2, char flag, void *p4)
{
    if (flag)
    {
        Str_004CA2C0_004CA2C0 s1;
        if ((*(G_004CA2C0_004CA2C0 **)0xb43da0)->V31(p4))
            s1.Assign(&Str_004CA2C0_004CA2C0(0xea5524eb, 0xca5d4f33, 1));
        else
            s1.Assign(&Str_004CA2C0_004CA2C0(0xea5524eb, 0x6a5d4f37, 1));
        char ok = 0;
        if (p1)
        {
            Out_004CA2C0_004CA2C0 *o;
            if (p1->V37(p2, 0x212cdc1f, &o))
            {
                o->V4(&s1);
                o->V2();
                ok = 1;
            }
        }
        return ok;
    }
    return 1;
}
#pragma code_seg()
