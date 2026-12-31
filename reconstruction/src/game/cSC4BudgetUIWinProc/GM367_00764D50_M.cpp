void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_00764D50 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct M_00764D50 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1(); virtual void vfn_0x38();
    virtual void V15(Str_00764D50 *); };
struct G_00764D50 {
    virtual void aX_00764D50A0(); virtual void aX_00764D50A1(); virtual void aX_00764D50A2(); virtual void aX_00764D50A3();
    virtual void aX_00764D50B0(); virtual void aX_00764D50B1(); virtual void aX_00764D50B2(); virtual void aX_00764D50B3();
    virtual void aX_00764D50C0(); virtual void aX_00764D50C1(); virtual void aX_00764D50C2(); virtual void aX_00764D50C3();
    virtual void aX_00764D50D0(); virtual void aX_00764D50D1(); virtual void aX_00764D50D2(); virtual void aX_00764D50D3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1();
    virtual M_00764D50 *V38(int); };
G_00764D50 *__cdecl Fn_00913D7A();
struct FT_00764D50;
struct X_00764D50 { FT_00764D50 *vt; };
struct FT_00764D50 { void *pad[27]; void (__cdecl *f)(X_00764D50 *, const char *, int, const char *, int); };
#pragma code_seg(".text$00764D50")
void __stdcall PrintPercentageString_00764D50(int a1, int a2, X_00764D50 *x)
{
    Str_00764D50 s; SINIT(s);
    Fn_00913D7A()->V38(0)->V15(&s);
    x->vt->f(x, (const char *)0xab4a68, a1, s.b, a2);
    SFREE(s);
}
#pragma code_seg()
