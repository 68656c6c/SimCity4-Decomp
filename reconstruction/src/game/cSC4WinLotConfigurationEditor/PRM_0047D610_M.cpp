void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_47D610 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct B_47D610 {
    virtual void aAP0(); virtual void aAP1(); virtual void aAP2(); virtual void aAP3();
    virtual void aAQ0(); virtual void aAQ1(); virtual void aAQ2(); virtual void aAQ3();
    virtual void aBP0(); virtual void aBP1(); virtual void aBP2(); virtual void aBP3();
    virtual void aBQ0(); virtual void aBQ1(); virtual void aBQ2(); virtual void aBQ3();
    virtual void aCP0(); virtual void aCP1(); virtual void aCP2(); virtual void aCP3();
    virtual void aCQ0(); virtual void aCQ1(); virtual void aCQ2(); virtual void aCQ3();
    virtual void aDP0(); virtual void aDP1(); virtual void aDP2(); virtual void aDP3();
    virtual void aDQ0(); virtual void aDQ1(); virtual void aDQ2(); virtual void aDQ3();
    virtual void bP0(); virtual void bP1(); virtual void bP2(); virtual void bP3();
    virtual void bQ0(); virtual void bQ1(); virtual void bQ2(); virtual void bQ3();
    virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
    virtual int V44(unsigned, Str_47D610 *, unsigned, int, int); };
struct C_47D610 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void V4(Str_47D610 *); };
struct T_47D610 { char pad_u1[4]; B_47D610 *b4; char pad_0x8[0x190 - 8]; C_47D610 *c190; int F(unsigned a, unsigned b); };
#pragma code_seg(".text$0047D610")
int T_47D610::F(unsigned a, unsigned b)
{
    Str_47D610 s;
    SINIT(s);
    C_47D610 * c_11 = c190;
    if (c_11)
    {
        c_11->V4(&s);
    }
    unsigned r = b4->V44(a, &s, b, 1, 0);
    SFREE(s);
    return r;
}
#pragma code_seg()
