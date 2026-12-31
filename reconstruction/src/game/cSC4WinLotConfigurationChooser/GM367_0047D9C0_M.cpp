void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_0047D9C0 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
void __cdecl Fn_0090F574(Str_0047D9C0 *s, const char *fmt, unsigned v);
struct Obj_0047D9C0 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void bXA0(); virtual void bXA1(); virtual void bXA2(); virtual void bXA3();
    virtual void bXB0(); virtual void bXB1(); virtual void bXB2(); virtual void bXB3();
    virtual void bXC0(); virtual void bXC1(); virtual void bXC2(); virtual void bXC3();
    virtual void bXD0(); virtual void bXD1(); virtual void bXD2(); virtual void bXD3();
    virtual void bYA0(); virtual void bYA1(); virtual void bYA2(); virtual void bYA3();
    virtual void bYB0(); virtual void bYB1(); virtual void bYB2(); virtual void bYB3();
    virtual void bYC0(); virtual void bYC1(); virtual void bYC2(); virtual void bYC3();
    virtual void bYD0(); virtual void bYD1(); virtual void bYD2(); virtual void bYD3();
    virtual void cXA0(); virtual void cXA1(); virtual void cXA2(); virtual void cXA3();
    virtual void cXB0(); virtual void cXB1(); virtual void cXB2(); virtual void cXB3();
    virtual void cXC0(); virtual void cXC1(); virtual void cXC2(); virtual void cXC3();
    virtual void cXD0(); virtual void cXD1(); virtual void cXD2(); virtual void cXD3();
    virtual void cYA0(); virtual void cYA1(); virtual void cYA2(); virtual void cYA3();
    virtual void cYB0(); virtual void cYB1(); virtual void cYB2(); virtual void cYB3();
    virtual void cYC0(); virtual void cYC1(); virtual void cYC2(); virtual void cYC3();
    virtual void cYD0(); virtual void cYD1(); virtual void cYD2(); virtual void cYD3();
    virtual void vfn_0x180(); virtual void vfn_0x184(); virtual void vfn_0x188(); virtual void vfn_0x18c();
    virtual void vfn_0x190();
    virtual void V101(int, int, int);
    virtual void fA0(); virtual void fA1(); virtual void fA2(); virtual void fA3();
    virtual void fB0(); virtual void fB1(); virtual void fB2(); virtual void fB3();
    virtual void fC0(); virtual void fC1(); virtual void fC2(); virtual void fC3();
    virtual void fD0(); virtual void fD1(); virtual void fD2(); virtual void fD3();
    virtual void gP0(); virtual void gP1(); virtual void gP2(); virtual void gP3();
    virtual void gQ0(); virtual void gQ1(); virtual void gQ2(); virtual void gQ3();
    virtual void vfn_0x1f8(); virtual void vfn_0x1fc(); virtual void vfn_0x200(); virtual void vfn_0x204();
    virtual void vfn_0x208(); virtual void vfn_0x20c(); virtual void vfn_0x210();
    virtual bool V133(char *, int, int, int, int, int, int *, int *, int); };
struct T_0047D9C0 { char unknown_0x00[0x12c]; Obj_0047D9C0 *o; bool F(unsigned id); };
#pragma code_seg(".text$0047D9C0")
bool T_0047D9C0::F(unsigned id)
{
    Str_0047D9C0 s; SINIT(s);
    Fn_0090F574(&s, (const char *)0xa8d784, id);
    int w, u;
    if (o->V133(s.b, s.e - s.b, 0, 1, 0, 0x7fffffff, &w, &u, 1))
        o->V101(u, 1, 0);
    SFREE(s);
    return false;
}
#pragma code_seg()
