void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_004D7FC0 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct Ob_004D7FC0 { virtual void v0(); virtual void V1(); virtual void V2(); virtual int V3(); virtual void v4(); virtual void V5(Str_004D7FC0 *); virtual void V6(int); };
struct Gl_004D7FC0 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void bP0(); virtual void bP1(); virtual void bP2(); virtual void bP3();
    virtual void bQ0(); virtual void bQ1(); virtual void bQ2(); virtual void bQ3();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual void V29(int); };
extern Gl_004D7FC0 *DAT_00b43d10;
struct W_004D7FC0 { char unknown_0x00[0x30]; Ob_004D7FC0 *cur; void F(Ob_004D7FC0 *n); };
#pragma code_seg(".text$004D7FC0")
void W_004D7FC0::F(Ob_004D7FC0 *n)
{
    if (n != cur) {
        if (cur) {
            Str_004D7FC0 s; SINIT(s);
            cur->V5(&s);
            if (s.b == s.e) {
                Gl_004D7FC0 *g = DAT_00b43d10;
                g->V29(cur->V3());
            } else {
                cur->V6(0);
            }
            SFREE(s);
        }
        Ob_004D7FC0 *old = cur;
        if (n != old) {
            if (n) n->V1();
            cur = n;
            if (old) old->V2();
        }
        if (n) n->V6(1);
    }
}
#pragma code_seg()
