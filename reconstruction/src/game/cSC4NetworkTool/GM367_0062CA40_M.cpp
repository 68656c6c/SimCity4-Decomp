void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_0062CA40 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct D_0062CA40 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void V3(char *, int); };
struct T_0062CA40 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD_0062CA400(); virtual void aD_0062CA401(); virtual void aD_0062CA402(); virtual void aD_0062CA403();
    virtual void bA0(); virtual void bA1(); virtual void bA2(); virtual void bA3();
    virtual void bB0(); virtual void bB1(); virtual void bB2(); virtual void bB3();
    virtual void bC0(); virtual void bC1(); virtual void bC2(); virtual void bC3();
    virtual void bD_0062CA400(); virtual void bD_0062CA401(); virtual void bD_0062CA402(); virtual void bD_0062CA403();
    virtual void cA0(); virtual void cA1(); virtual void cA2(); virtual void cA3();
    virtual void cB0(); virtual void cB1(); virtual void cB2(); virtual void cB3();
    virtual void cC0(); virtual void cC1(); virtual void cC2(); virtual void cC3();
    virtual void cD_0062CA400(); virtual void cD_0062CA401(); virtual void cD_0062CA402(); virtual void cD_0062CA403();
    virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc();
    virtual void V52(int, Str_0062CA40 *); char pad_0x0[0x208 - 0x0]; int f20c; void F(D_0062CA40 *arg); };
#pragma code_seg(".text$0062CA40")
void T_0062CA40::F(D_0062CA40 *arg)
{
    Str_0062CA40 s; SINIT(s);
    V52(f20c, &s);
    arg->V3(s.b, s.e - s.b);
    SFREE(s);
}
#pragma code_seg()
