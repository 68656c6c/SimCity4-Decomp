void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_66C060_0066C060 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
extern char DAT_00aae160[];
int __cdecl FUN_0090f574(Str_66C060_0066C060 *s, const char *fmt, ...);
struct Q_66C060_0066C060 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void bXA0(); virtual void bXA1(); virtual void bXA2(); virtual void bXA3();
    virtual void bXB0(); virtual void bXB1(); virtual void bXB2(); virtual void bXB3();
    virtual void bXC0(); virtual void bXC1(); virtual void bXC2(); virtual void bXC3();
    virtual void bXD0(); virtual void bXD1(); virtual void bXD2(); virtual void bXD3();
    virtual void bYA0(); virtual void bYA1(); virtual void bYA2(); virtual void bYA3();
    virtual void bYB0(); virtual void bYB1(); virtual void bYB2(); virtual void bYB3();
    virtual void bYC0(); virtual void bYC1(); virtual void bYC2(); virtual void bYC3();
    virtual void bYD0(); virtual void bYD1(); virtual void bYD2(); virtual void bYD3();
    virtual void cP0(); virtual void cP1(); virtual void cP2(); virtual void cP3();
    virtual void cQ0(); virtual void cQ1(); virtual void cQ2(); virtual void cQ3();
    virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8();
    virtual void e();
    virtual void V48(Str_66C060_0066C060 *, int); };
struct P_66C060_0066C060 { virtual void V0(unsigned, Q_66C060_0066C060 **); };
struct T_66C060_0066C060 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void vfn_0x80(); virtual void vfn_0x84();
    virtual P_66C060_0066C060 *V34(unsigned); void F(float a, float b); };
#pragma code_seg(".text$0066C060")
void T_66C060_0066C060::F(float a, float b)
{
    Str_66C060_0066C060 s; SINIT(s);
    P_66C060_0066C060 *p = V34(0x26c10a3e);
    if (p) {
        Q_66C060_0066C060 *q;
        p->V0(0x231a1c57, &q);
        FUN_0090f574(&s, DAT_00aae160, (double)a);
        q->V48(&s, 0);
        q->Release();
        p = V34(0x26c10a3f);
        if (p) {
            p->V0(0x231a1c57, &q);
            FUN_0090f574(&s, DAT_00aae160, (double)b);
            q->V48(&s, 0);
            q->Release();
        }
    }
    SFREE(s);
}
#pragma code_seg()

