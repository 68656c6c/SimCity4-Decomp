void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_42C820 { void *vt; char *b, *e, *c; int z; void Range_4081d0(const char *f, const char *l, void *al); };
struct Vec_42C820 { char *b, *e, *c; };
struct VT_42C820 { unsigned vt; };
struct SS_42C820 : VT_42C820, Vec_42C820 { unsigned z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct G_42C820 {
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
    virtual void cP0(); virtual void cP1(); virtual void cP2(); virtual void cP3();
    virtual void cQ0(); virtual void cQ1(); virtual void cQ2(); virtual void cQ3();
    virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8(); virtual void vfn_0xec();
    virtual void e();
    virtual void V61(Str_42C820 *); };
struct X_42C820 { void Fn_435610(void *q, Str_42C820 *s); };
extern G_42C820 *DAT_00b43c94;
struct T_42C820 {
    char pad_u1[8]; void *a8; char pad_0xc[0x74 - 0xc]; void *q74; SS_42C820 m78; char pad_0x8c[0x154 - 0x8c]; X_42C820 *x154; char c158;
    void ShowLocation();
};
#pragma code_seg(".text$0042C820")
void T_42C820::ShowLocation()
{
    if (a8)
    {
        Str_42C820 s;
        SINIT(s);
        if (!q74)
        {
            DAT_00b43c94->V61(&s);
            Vec_42C820 *v = &m78;
            char junk;
            ((Str_42C820 *)&s.b)->Range_4081d0(v->b, v->e, &junk);
        }
        x154->Fn_435610(q74, &s);
        c158 = 1;
        SFREE(s);
    }
}
#pragma code_seg()
