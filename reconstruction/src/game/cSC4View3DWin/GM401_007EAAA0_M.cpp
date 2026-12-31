void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_007EAAA0 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct M_007EAAA0 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void b0(); virtual void b1();
    virtual void V18(__int64 v, Str_007EAAA0 *s); };
struct G_007EAAA0 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94();
    virtual M_007EAAA0 *V38(int); };
struct Gb_007EAAA0 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual int V16(); };
struct D_007EAAA0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void V4(Str_007EAAA0 *); };
G_007EAAA0 *__cdecl Fn_00913D7A();
extern Gb_007EAAA0 *DAT_00b43da4;
struct W_007EAAA0 { char unknown_0x00[0x318]; D_007EAAA0 *d; void F(); };
#pragma code_seg(".text$007EAAA0")
void W_007EAAA0::F()
{
    if (d) {
        int v = 0;
        if (DAT_00b43da4) v = DAT_00b43da4->V16();
        Str_007EAAA0 s; SINIT(s);
        Fn_00913D7A()->V38(0)->V18(v, &s);
        d->V4(&s);
        SFREE(s);
    }
}
#pragma code_seg()
