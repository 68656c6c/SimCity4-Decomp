void __cdecl gm1322_Free_7B77B0_007B77B0(void *p);
struct __declspec(novtable) gm1322_I_7B77B0_007B77B0 { virtual void s0_007B77B0(); };
struct gm1322_SB_7B77B0_007B77B0 { void *p, *f, *e; ~gm1322_SB_7B77B0_007B77B0() { if (p) gm1322_Free_7B77B0_007B77B0(p); } };
struct gm1322_S_7B77B0_007B77B0 : gm1322_I_7B77B0_007B77B0, gm1322_SB_7B77B0_007B77B0 { int ref; virtual void s0_007B77B0(); ~gm1322_S_7B77B0_007B77B0() {} };
struct gm1322_E_7B77B0_007B77B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual ~gm1322_E_7B77B0_007B77B0(); char unknown_0x04[0x10]; };
struct gm1322_V_7B77B0_007B77B0 {
  gm1322_E_7B77B0_007B77B0 *b, *e, *c;
  ~gm1322_V_7B77B0_007B77B0() {
    gm1322_E_7B77B0_007B77B0 *last = e;
    for (gm1322_E_7B77B0_007B77B0 *it = b; it != last; ++it) it->~gm1322_E_7B77B0_007B77B0();
    if (b) gm1322_Free_7B77B0_007B77B0(b);
  }
};
struct gm1322_L_7B77B0_007B77B0 { void *node; void Clear(); ~gm1322_L_7B77B0_007B77B0() { Clear(); if (node) gm1322_Free_7B77B0_007B77B0(node); } };
struct gm1322_X_7B77B0_007B77B0 {
  char unknown_0x04[0x3c];
  gm1322_S_7B77B0_007B77B0 s40;
  gm1322_V_7B77B0_007B77B0 v54;
  gm1322_S_7B77B0_007B77B0 s60;
  gm1322_L_7B77B0_007B77B0 l74;
  gm1322_S_7B77B0_007B77B0 s78, s8c, sa0;
  char unknown_0xb4[8];
  gm1322_V_7B77B0_007B77B0 vbc;
  virtual void v0_007B77B0();
  ~gm1322_X_7B77B0_007B77B0();
};
#pragma code_seg(".text$007B77B0")
gm1322_X_7B77B0_007B77B0::~gm1322_X_7B77B0_007B77B0()
{
}
#pragma code_seg()









