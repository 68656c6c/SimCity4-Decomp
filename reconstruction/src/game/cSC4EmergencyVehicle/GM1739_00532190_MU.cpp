// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_00532190 { T v; W_prmw_00532190() {} W_prmw_00532190(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00532190 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 00532190
struct Z53_00532190 { int a, b, c; __forceinline Z53_00532190(int v) : a(v), b(v), c(v) {} Z53_00532190(const Z53_00532190 &o) : a(o.a), b(o.b), c(o.c) {} };
struct R53_00532190 { virtual void v0_00532190(); virtual void v1_00532190(); virtual void Release(); };
extern unsigned G53_00532190;
struct C53_00532190 {
  unsigned v0_00532190, v4, v8, vc; char pad_0x10[0x10]; unsigned v20; char pad_0x24[0x14]; unsigned v38; char pad_0x3c[0x2b8 - 0x3c];
  unsigned g[3]; int f2c4; char b2c8; char b2c9; W_prmw_00532190<short> w2ca; int f2cc; char *f2d0; int f2d4;
  void Init5628f0_00532190(int a, Z53_00532190 z);
  C53_00532190 *C();
};
#pragma code_seg(".text$00532190")
C53_00532190 *C53_00532190::C()
{
    Init5628f0_00532190(0, Z53_00532190(0));
    v0_00532190 = 0xa981e0;
    v4 = 0xa98158;
    v8 = 0xa9813c;
    vc = 0xa980d8;
    v20 = 0xa980c4;
    v38 = 0xa980b4;
    for (int i = 0; i < 3; i++) g[i] = G53_00532190;
    f2d0 = 0;
    f2d4 = 0;
    f2cc = 0;
    b2c8 = 0;
    f2c4 = 0;
    w2ca = 0;
    char *p = f2d0;
    if (p != 0)
    {
        f2d0 = 0;
        int *vb = *(int**)(p + 4);
        R53_00532190 *r = (R53_00532190*)(p + vb[1] + 4);
        r->Release();
    }
    return this;
}
#pragma code_seg()



