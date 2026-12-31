void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_00688100 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct Q_00688100 { virtual void v0(); virtual void v1(); virtual void Rel();
    virtual void aXA_006881000(); virtual void aXA_006881001(); virtual void aXA_006881002(); virtual void aXA_006881003();
    virtual void aXB_006881000(); virtual void aXB_006881001(); virtual void aXB_006881002(); virtual void aXB_006881003();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA_006881000(); virtual void aYA_006881001(); virtual void aYA_006881002(); virtual void aYA_006881003();
    virtual void aYB_006881000(); virtual void aYB_006881001(); virtual void aYB_006881002(); virtual void aYB_006881003();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void bP0(); virtual void bP1(); virtual void bP2(); virtual void bP3();
    virtual void bQ_006881000(); virtual void bQ_006881001(); virtual void bQ_006881002(); virtual void bQ_006881003();
    virtual void vfn_0xac(); virtual void vfn_0xb0();
    virtual void V45(Str_00688100 *); };
struct Pv_00688100 { virtual bool V0(unsigned, Q_00688100 **); };
struct A_00688100 {
    virtual void aXA_006881000(); virtual void aXA_006881001(); virtual void aXA_006881002(); virtual void aXA_006881003();
    virtual void aXB_006881000(); virtual void aXB_006881001(); virtual void aXB_006881002(); virtual void aXB_006881003();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA_006881000(); virtual void aYA_006881001(); virtual void aYA_006881002(); virtual void aYA_006881003();
    virtual void aYB_006881000(); virtual void aYB_006881001(); virtual void aYB_006881002(); virtual void aYB_006881003();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1();
    virtual Pv_00688100 *V34(unsigned); };
struct B_00688100 {
    virtual void aXA_006881000(); virtual void aXA_006881001(); virtual void aXA_006881002(); virtual void aXA_006881003();
    virtual void aXB_006881000(); virtual void aXB_006881001(); virtual void aXB_006881002(); virtual void aXB_006881003();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA_006881000(); virtual void aYA_006881001(); virtual void aYA_006881002(); virtual void aYA_006881003();
    virtual void aYB_006881000(); virtual void aYB_006881001(); virtual void aYB_006881002(); virtual void aYB_006881003();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void bA_006881000(); virtual void bA_006881001(); virtual void bA_006881002(); virtual void bA_006881003();
    virtual void bB_006881000(); virtual void bB_006881001(); virtual void bB_006881002(); virtual void bB_006881003();
    virtual void bC0(); virtual void bC1(); virtual void bC2(); virtual void bC3();
    virtual void bD0(); virtual void bD1(); virtual void bD2(); virtual void bD3();
    virtual void cP0(); virtual void cP1(); virtual void cP2(); virtual void cP3();
    virtual void cQ_006881000(); virtual void cQ_006881001(); virtual void cQ_006881002(); virtual void cQ_006881003();
    virtual void V56(Str_00688100 *); };
struct Arg_00688100 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void b0(); virtual void b1();
    virtual void V6(B_00688100 *); };
struct T_00688100 { void GetValue(Arg_00688100 *arg); };
#pragma code_seg(".text$00688100")
void T_00688100::GetValue(Arg_00688100 *arg)
{
    Str_00688100 s; SINIT(s);
    Pv_00688100 *p = ((A_00688100 *)((char *)this - 0xd8))->V34(0xf9e2e9e4);
    if (p) {
        Q_00688100 *q;
        if (p->V0(0x231a1c57, &q)) {
            q->V45(&s);
            q->Rel();
            ((B_00688100 *)((char *)this + 4))->V56(&s);
        }
    }
    arg->V6((B_00688100 *)((char *)this + 4));
    SFREE(s);
}
#pragma code_seg()
