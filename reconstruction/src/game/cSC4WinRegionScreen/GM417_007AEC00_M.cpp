void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_007AEC00 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct F_007AEC00 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual void b0(); virtual void b1();
    virtual int V10(); };
struct C_007AEC00 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual void b0(); virtual void b1(); virtual void b2();
    virtual F_007AEC00 **V11(unsigned, unsigned); };
struct B_007AEC00 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual C_007AEC00 *V8(); };
struct A_007AEC00 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1();
    virtual B_007AEC00 *V34(); };
struct M_007AEC00 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void b0(); virtual void b1();
    virtual void V18(__int64 v, Str_007AEC00 *s); };
struct G_007AEC00 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94();
    virtual M_007AEC00 *V38(int); };
struct H_007AEC00 {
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
    virtual void cP0(); virtual void cP1(); virtual void cP2(); virtual void cP3();
    virtual void cQ0(); virtual void cQ1(); virtual void cQ2(); virtual void cQ3();
    virtual void vfn_0x120(); virtual void vfn_0x124();
    virtual void V74(Str_007AEC00 *); };
struct El_007AEC00 { char unknown_0x00[8]; unsigned a, b; char unknown_0x10[0x70]; };
G_007AEC00 *__cdecl Fn_00913D7A();
extern A_007AEC00 *DAT_00b43c94;
struct W_007AEC00 {
    virtual void aXA0(); virtual void aXA1(); virtual void aXA2(); virtual void aXA3();
    virtual void aXB0(); virtual void aXB1(); virtual void aXB2(); virtual void aXB3();
    virtual void aXC0(); virtual void aXC1(); virtual void aXC2(); virtual void aXC3();
    virtual void aXD0(); virtual void aXD1(); virtual void aXD2(); virtual void aXD3();
    virtual void aYA0(); virtual void aYA1(); virtual void aYA2(); virtual void aYA3();
    virtual void aYB0(); virtual void aYB1(); virtual void aYB2(); virtual void aYB3();
    virtual void aYC0(); virtual void aYC1(); virtual void aYC2(); virtual void aYC3();
    virtual void aYD0(); virtual void aYD1(); virtual void aYD2(); virtual void aYD3();
    virtual void b0(); virtual void b1(); virtual void b2();
    virtual H_007AEC00 *V35(unsigned);
    char pad_0x4[0x118 - 4];
    El_007AEC00 *b, *e;
    void F();
};
#pragma code_seg(".text$007AEC00")
void W_007AEC00::F()
{
    El_007AEC00 *i = b;
    El_007AEC00 *last = e;
    int total = 0;
    if (i != last) {
        do {
            F_007AEC00 **p = DAT_00b43c94->V34()->V8()->V11(i->a, i->b);
            if (p) total += (*p)->V10();
            ++i;
        } while (i != last);
    }
    M_007AEC00 *m = Fn_00913D7A()->V38(0);
    Str_007AEC00 s; SINIT(s);
    m->V18((__int64)total, &s);
    V35(0xc9e41918)->V74(&s);
    SFREE(s);
}
#pragma code_seg()

