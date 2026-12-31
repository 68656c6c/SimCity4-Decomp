void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_005F9B50 { void *vt; char *b, *e, *c; int z; __declspec(dllimport) void FromChar(const char *s); };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct M_005F9B50 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void b0();
    virtual void V17(double, int, int, Str_005F9B50 *); };
struct G_005F9B50 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94();
    virtual M_005F9B50 *V38(int); };
G_005F9B50 *__cdecl Fn_00913D7A();
#pragma code_seg(".text$005F9B50")
void __cdecl F(double d, int p, int q)
{
    Str_005F9B50 s; SINIT(s);
    s.FromChar((const char *)0xa90a6c);
    Fn_00913D7A()->V38(0)->V17(d, p, q, &s);
    SFREE(s);
}
#pragma code_seg()
