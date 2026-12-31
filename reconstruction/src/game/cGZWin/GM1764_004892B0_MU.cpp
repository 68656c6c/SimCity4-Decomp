extern char PTR_FUN_00a80810_004892B0[];
void RZSTLFree(void *block);
struct Str10_004892B0 { void *vt; void *p; Str10_004892B0 *Ctor_00408480(const char *s); int _pad_prm[3]; };
struct Ref10_004892B0 { virtual void a0_004892B0(); virtual void AddRef(); virtual void Release(); };
struct Sub10_004892B0 { virtual void s0_004892B0(); virtual void s1(); virtual void s2(); virtual void s3_004892B0(); virtual void s4_004892B0(); virtual void s5_004892B0(); virtual void Set(int a, int b); };
struct Par10_004892B0 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4_004892B0(); virtual void c5_004892B0(); virtual void Send(void *from, unsigned id, int x, int y, int z); };
struct Font10_004892B0 { };
struct FontF10_004892B0 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void b4_004892B0(); virtual void b5_004892B0(); virtual void b6_004892B0(); virtual Font10_004892B0 *Create(Str10_004892B0 *s, int a, int b, int c, int d); };
struct AR10_004892B0 { Ref10_004892B0 *p; AR10_004892B0 &operator=(Ref10_004892B0 *n) { Ref10_004892B0 *o = p; if (n != o) { if (n) n->AddRef(); p = n; if (o) o->Release(); } return *this; } };
struct Win10_004892B0 {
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
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void V68_004892B0(unsigned a, int b);
    virtual void dA0(); virtual void dA1(); virtual void dA2(); virtual void dA3();
    virtual void dB0(); virtual void dB1(); virtual void dB2(); virtual void dB3();
    virtual void dC0(); virtual void dC1(); virtual void dC2(); virtual void dC3();
    virtual void dD0(); virtual void dD1(); virtual void dD2(); virtual void dD3();
    virtual void V85_004892B0(int a, int b);
    Par10_004892B0 *m4;
    char pad_0x8[0xd8 - 8];
    Sub10_004892B0 sub;
    char pad_0xdc[0x130 - 0xdc];
    Font10_004892B0 *m130;
    char pad_0x134[0x140 - 0x134];
    long m140;
    char pad_0x144[0x160 - 0x144];
    AR10_004892B0 m160;
    bool Fn_0099bc31_004892B0();
    void Fn_0099afa8_004892B0();
    void Fn_0047ae20_004892B0();
    bool F();
};
extern char DAT_00b21674_004892B0;
extern Ref10_004892B0 *DAT_00b43d18_004892B0;
void FUN_00486f20_004892B0();
FontF10_004892B0 *FUN_00913d22_004892B0();
#pragma code_seg(".text$004892B0")
bool Win10_004892B0::F()
{
    if (!DAT_00b21674_004892B0)
    {
        FUN_00486f20_004892B0();
    }
    if (!Fn_0099bc31_004892B0())
    {
        V68_004892B0(0x10000, 1);
        sub.Set(1, 1);
        sub.Set(0x10, 1);
        sub.Set(0x100, 0);
        sub.Set(4, 0);
        Fn_0099afa8_004892B0();
        if (!m130)
        {
            Str10_004892B0 s;
            m130 = FUN_00913d22_004892B0()->Create(s.Ctor_00408480("Arial"), 0, 0xc, 0, 1);
            s.vt = PTR_FUN_00a80810_004892B0;
            if (s.p)
                RZSTLFree(s.p);
        }
        m160 = DAT_00b43d18_004892B0;
        m4->Send(this, 0x920b687, 0, 0, 0);
        Fn_0047ae20_004892B0();
        V85_004892B0(m140, 1);
    }
    return true;
}
#pragma code_seg()

