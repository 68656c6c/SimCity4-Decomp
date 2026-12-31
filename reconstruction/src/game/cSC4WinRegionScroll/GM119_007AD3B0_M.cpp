struct G119_P_007AD3B0 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void fa(); virtual void fb(); virtual void fc(); virtual void fd();
    virtual void ga(); virtual void gb(); virtual void gc(); virtual void gd();
    virtual void z0();
  virtual void M74(void *w); };
struct G119_W_007AD3B0 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual void M40(void *p);
    virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4(); virtual void e5(); virtual void e6(); virtual void e7(); virtual void e8();
    virtual void e9(); virtual void e10(); virtual void e11(); virtual void e12(); virtual void e13(); virtual void e14(); virtual void e15(); virtual void e16(); virtual void e17();
    virtual void *M88(unsigned id);
    virtual void fa(); virtual void fb(); virtual void fc(); virtual void fd();
    virtual void ga(); virtual void gb(); virtual void gc(); virtual void gd();
    virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8();
    virtual void vfn_0xbc(); virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void id();
    virtual void vfn_0xcc(); virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8();
    virtual void vfn_0xdc(); virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8();
    virtual void vfn_0xec(); virtual void vfn_0xf0(); virtual void vfn_0xf4(); virtual void vfn_0xf8();
    virtual void vfn_0xfc(); virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108();
    virtual void z1();
    virtual void M110(int a, int b);
    G119_P_007AD3B0 *parent;
    void F_007AC620(int a, int b);
    bool GZOnMouseDownR(int a, int b, int c);
};
#pragma code_seg(".text$007AD3B0")
bool G119_W_007AD3B0::GZOnMouseDownR(int a, int b, int c)
{
    void *p = M88(0x48e945b4);
    if (p) M40(p);
    M110(0x200000, 0);
    parent->M74(this);
    F_007AC620(a, b);
    return true;
}
#pragma code_seg()
