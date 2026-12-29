//@@block 004E4CE0
struct K11Rect_004E4CE0 { int a, b, c, d; };
struct K11Grp_004E4CE0 { void Clear(int); };
struct K11Layer_004E4CE0 {
    char pad_u1[0x10]; K11Rect_004E4CE0 r; char pad_0x20[8]; K11Grp_004E4CE0* g28; K11Grp_004E4CE0* g2c; char pad_0x30[0x124 - 0x30];
    int m124; int m128; char b12c; char b12d; char pad_0x12e[2]; int m130; int m134; char pad_0x138[0x144 - 0x138];
    unsigned* bp144; int bo148; char pad_0x14c[0x158 - 0x14c];
    unsigned* bp158; int bo15c; char pad_0x160[0x16c - 0x160];
    unsigned* bp16c; int bo170; char pad_0x174[0x220 - 0x174];
    int n220; char pad_0x224[0x23c - 0x224]; int n23c; char pad_0x240[0x258 - 0x240]; int n258;
    void BeginUpdate(const K11Rect_004E4CE0* rr);
};
struct K11It_004E4CE0 {
    unsigned* p; unsigned off;
    __forceinline void adv(int i)
    {
        int n = i + off;
        p += n / 32;
        n = n % 32;
        if (n < 0) { off = (unsigned)n + 32; --p; }
        else off = (unsigned)n;
    }
};
struct K11Ref_004E4CE0 {
    unsigned* p; unsigned m;
    __forceinline K11Ref_004E4CE0(unsigned* a, unsigned b) : p(a), m(b) {}
    __forceinline void clr() { *p &= ~m; }
};
__forceinline void K11Clr_004E4CE0(int off, unsigned* base, int i)
{
    K11It_004E4CE0 t; t.p = base; t.off = off;
    t.adv(i);
    K11Ref_004E4CE0(t.p, 1u << t.off).clr();
}
#pragma code_seg(".text$004E4CE0")
void K11Layer_004E4CE0::BeginUpdate(const K11Rect_004E4CE0* rr)
{
    r = *rr;
    if (g28)
    {
        g28->Clear(1);
    }
    K11Grp_004E4CE0* c_213 = g2c;
    if (c_213 && c_213 != g28)
    {
        c_213->Clear(1);
    }
    m124 = 0;
    m128 = 0;
    b12c = 0;
    b12d = 0;
    m130 = 0;
    m134 = 0;
    int i;
    for (i = 0; i < n220; ++i)
        K11Clr_004E4CE0(bo148, bp144, i);
    for (i = 0; i < n23c; ++i)
        K11Clr_004E4CE0(bo15c, bp158, i);
    for (i = 0; i < n258; ++i)
        K11Clr_004E4CE0(bo170, bp16c, i);
}
#pragma code_seg()
















