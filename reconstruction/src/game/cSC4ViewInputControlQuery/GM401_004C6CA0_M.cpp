void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_004C6CA0 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct Out_004C6CA0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void V2(); virtual void vfn_0x0c(); virtual void V4(Str_004C6CA0 *); };
struct Q_004C6CA0 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90();
    virtual bool V37(int, unsigned, Out_004C6CA0 **); };
void __cdecl Fn_0090F574(Str_004C6CA0 *s, const char *fmt, unsigned v);
#pragma code_seg(".text$004C6CA0")
bool __cdecl SetStaticControlNumericPercent(Q_004C6CA0 *q, int a2, unsigned v)
{
    Str_004C6CA0 s; SINIT(s);
    Fn_0090F574(&s, (const char *)0xa90bb4, v);
    bool r = false;
    if (q) {
        Out_004C6CA0 *o;
        if (q->V37(a2, 0x212cdc1f, &o)) {
            o->V4(&s);
            o->V2();
            r = true;
        }
    }
    SFREE(s);
    return r;
}
#pragma code_seg()
