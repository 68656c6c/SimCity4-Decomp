void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_007EA970_007EA970 { void *vt; char *b, *e, *c; int z; };
#define SINIT_007EA970(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE_007EA970(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct R_007EA970_007EA970 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1();
    virtual __int64 V6(); };
struct A_007EA970_007EA970 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void bA0(); virtual void bA1(); virtual void bA2(); virtual void bA3();
    virtual void bB0(); virtual void bB1(); virtual void bB2(); virtual void bB3();
    virtual void bC0(); virtual void bC1(); virtual void bC2(); virtual void bC3();
    virtual void bD0(); virtual void bD1(); virtual void bD2(); virtual void bD3();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void vfn_0xcc();
    virtual R_007EA970_007EA970 *V52(); };
struct X_007EA970_007EA970 { int v; };
struct K_007EA970_007EA970 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1();
    virtual X_007EA970_007EA970 *V34(int, int, int); };
struct D_007EA970_007EA970 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void V4(Str_007EA970_007EA970 *);
    virtual void b0(); virtual void b1(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void V9(int, X_007EA970_007EA970 *); };
struct E_007EA970_007EA970 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual void V8(); virtual char V9(); };
void __cdecl FUN_005f9ab0_007EA970(__int64, Str_007EA970_007EA970 *);
extern A_007EA970_007EA970 *DAT_00b43cec_007EA970;
extern K_007EA970_007EA970 *DAT_00b43c9c_007EA970;
struct W_007EA970_007EA970 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void bP0(); virtual void bP1(); virtual void bP2(); virtual void bP3();
    virtual void bQ0(); virtual void bQ1(); virtual void bQ2(); virtual void bQ3();
    virtual void c0(); virtual void c1(); virtual void c2();
    virtual void V43_007EA970(int);
    char pad_0x4[0x2e8 - 4];
    E_007EA970_007EA970 *e;
    char pad_0x2ec[0x314 - 0x2ec];
    D_007EA970_007EA970 *d;
    char pad_0x318[0x3b0 - 0x318];
    int f3b0, f3b4, f3b8;
    void F();
};
#pragma code_seg(".text$007EA970")
void W_007EA970_007EA970::F()
{
    if (d)
    {
        if (!DAT_00b43cec_007EA970)
        {
            return;
        }
        __int64 v = DAT_00b43cec_007EA970->V52()->V6();
        Str_007EA970_007EA970 s;
        SINIT_007EA970(s);
        FUN_005f9ab0_007EA970(v, &s);
        d->V4(&s);
        if (v < 0)
            d->V9(0, DAT_00b43c9c_007EA970->V34(0x77, 0, 0));
        else
            d->V9(0, DAT_00b43c9c_007EA970->V34(0x44, 0x55, 0x66));
        if (f3b4 == 1 && f3b8 == 1)
        {
            V43_007EA970(f3b0);
        }
        SFREE_007EA970(s);
    }
    if (e->V9())
    {
        e->V8();
    }
}
#pragma code_seg()



