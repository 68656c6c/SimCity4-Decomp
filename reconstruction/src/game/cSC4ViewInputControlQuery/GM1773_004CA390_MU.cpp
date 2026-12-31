#include "cRZString.h"
struct Str_004CA390_004CA390 : cRZString {
    int a, b, c;
    Str_004CA390_004CA390();
    Str_004CA390_004CA390(unsigned id, unsigned grp, int x);
    Str_004CA390_004CA390 *Assign(Str_004CA390_004CA390 *o);
};
struct Out_004CA390_004CA390 { virtual void a0(); virtual void a1(); virtual void V2(); virtual void a3(); virtual void V4(Str_004CA390_004CA390 *); };
struct Q_004CA390_004CA390 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0();
    virtual bool V37(void *, unsigned, Out_004CA390_004CA390 **); };
struct G_004CA390_004CA390 {
    virtual void a0(); virtual void a1(); virtual void vfn_0x08(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0();
    virtual bool V9(void *); };
#pragma code_seg(".text$004CA390")
char __cdecl F_004CA390_004CA390(Q_004CA390_004CA390 *p1, void *p2, char flag, void *p4)
{
    if (flag)
    {
        Str_004CA390_004CA390 s1;
        if ((*(G_004CA390_004CA390 **)0xb43d94)->V9(p4))
            s1.Assign(&Str_004CA390_004CA390(0xea5524eb, 0xca5d4f33, 1));
        else
            s1.Assign(&Str_004CA390_004CA390(0xea5524eb, 0x6a5d4f37, 1));
        char ok = 0;
        if (p1)
        {
            Out_004CA390_004CA390 *o;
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
