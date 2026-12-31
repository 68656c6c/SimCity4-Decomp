void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_00454DA0 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct Q_00454DA0 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ_00454DA00(); virtual void aQ_00454DA01(); virtual void aQ_00454DA02(); virtual void aQ_00454DA03();
    virtual void b0(); virtual void b1();
    virtual void V10(Str_00454DA0 *); };
struct T_00454DA0 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ_00454DA00(); virtual void aQ_00454DA01(); virtual void aQ_00454DA02(); virtual void aQ_00454DA03();
    virtual void b0(); virtual void b1(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual bool V15(Str_00454DA0 *, int); char unknown_0x04[0x4c]; Q_00454DA0 *q; bool SaveCity(int a); };
#pragma code_seg(".text$00454DA0")
bool T_00454DA0::SaveCity(int a)
{
    bool r = false;
    if (q) {
        Str_00454DA0 s; SINIT(s);
        q->V10(&s);
        if (s.b != s.e && V15(&s, a))
            r = true;
        SFREE(s);
    }
    return r;
}
#pragma code_seg()
