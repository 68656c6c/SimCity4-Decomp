void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
template <class cSC4Region_004A5030> struct AP_004A5030 { cSC4Region_004A5030 *c; AP_004A5030(cSC4Region_004A5030 *x) : c(x) {} };
struct SB_004A5030 { char *b, *e; AP_004A5030<char> c; SB_004A5030() : b(0), e(0), c(0) { b = (char *)RZSTLAlloc(8); e = b; c.c = b + 8; } ~SB_004A5030() { if (b) RZSTLFree(b); } };
struct SS_004A5030 : SB_004A5030 { SS_004A5030() { *e = 0; } };
struct Str_004A5030 { void *vt; SS_004A5030 s; int z; Str_004A5030() { vt = (void *)0xa80810; z = 0; } ~Str_004A5030() { vt = (void *)0xa80810; } };
struct P4_004A5030 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void bP0(); virtual void bP1(); virtual void bP2(); virtual void bP3();
    virtual void bQ0(); virtual void bQ1(); virtual void bQ2(); virtual void bQ3();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void e0(); virtual void e1(); virtual void vfn_0x78();
    virtual void V31(Str_004A5030 *); };
struct O32_004A5030 {
    virtual void a0(); virtual void vfn_0x04(); virtual void a2(); virtual void vfn_0x0c();
    virtual void b();
    virtual void V5(int *, int *);
    virtual void cA0(); virtual void cA1(); virtual void cA2(); virtual void cA3();
    virtual void cB0(); virtual void cB1(); virtual void cB2(); virtual void cB3();
    virtual void cC0(); virtual void cC1(); virtual void cC2(); virtual void cC3();
    virtual void cD0(); virtual void cD1(); virtual void cD2(); virtual void cD3();
    virtual void dP0(); virtual void dP1(); virtual void dP2(); virtual void dP3();
    virtual void dQ0(); virtual void dQ1(); virtual void dQ2(); virtual void dQ3();
    virtual void e0(); virtual void e1();
    virtual void V32(Str_004A5030 *); };
bool __cdecl Fn_005DC220_004A5030(Str_004A5030 *s, O32_004A5030 **o);
struct cSC4Region_004A5030 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual P4_004A5030 **V11_004A5030(int, int); virtual void V12_004A5030(O32_004A5030 *); virtual void V13_004A5030(P4_004A5030 ***); void ReloadCity(P4_004A5030 ***a); };
#pragma code_seg(".text$004A5030")
void cSC4Region_004A5030::ReloadCity(P4_004A5030 ***a)
{
    Str_004A5030 s;
    P4_004A5030 ***a0 = a;
    (**a0)->V31(&s);
    V13_004A5030(a0);
    O32_004A5030 *o = 0;
    if (Fn_005DC220_004A5030(&s, &o))
    {
        o->V32(&s);
        V12_004A5030(o);
        int x, y;
        o->V5(&x, &y);
        *a0 = V11_004A5030(x, y);
    }
    if (o)
        o->a2();
}
#pragma code_seg()
