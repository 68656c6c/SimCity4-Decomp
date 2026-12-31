void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_0057DC20 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
extern char DAT_00a9e858[];
int __cdecl FUN_0090f574(Str_0057DC20 *s, const char *fmt, ...);
struct O_0057DC20 {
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
    virtual void vfn_0xa0();
    virtual void V41(Str_0057DC20 *, Str_0057DC20 *); virtual void V42(); virtual void V43(Str_0057DC20 *); };
struct cSC4DisasterInstanceRiot_0057DC20 {
    char unknown_0x00[0x4c];
    unsigned cnt;
    void UpdateRiotEffects(O_0057DC20 *o, int idx);
};
#pragma code_seg(".text$0057DC20")
void cSC4DisasterInstanceRiot_0057DC20::UpdateRiotEffects(O_0057DC20 *o, int idx)
{
    Str_0057DC20 s; SINIT(s);
    for (unsigned i = 0; i < cnt; i++) {
        FUN_0090f574(&s, DAT_00a9e858, i + 1);
        o->V43(&s);
    }
    if (idx >= 0 && (unsigned)idx < cnt) {
        FUN_0090f574(&s, DAT_00a9e858, idx + 1);
        o->V41(&s, &s);
    }
    SFREE(s);
}
#pragma code_seg()





