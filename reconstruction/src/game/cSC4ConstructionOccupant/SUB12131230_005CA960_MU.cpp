struct VB_5CA960_005CA960 { virtual void v0_005CA960(); };
struct If8_5CA960_005CA960 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual void ea(); virtual void eb(); virtual void ec(); virtual void ed();
    virtual void fa(); virtual void fb(); virtual void fc(); virtual void fd();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void h();
    virtual void Show(int);
    virtual void i();
    virtual void Hide_005CA960(int); char unknown_0x04[0x34]; };
struct Sel_5CA960_005CA960 { virtual void a(); virtual void b(); virtual void Release(); virtual bool Test(If8_5CA960_005CA960 *p); };
struct Reg_5CA960_005CA960 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void fa(); virtual void fb(); virtual void fc(); virtual void fd();
    virtual void d(); virtual void vfn_0x44();
    virtual void Find(Sel_5CA960_005CA960 **out); };
struct Mgr_5CA960_005CA960 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual void ea(); virtual void eb(); virtual void ec(); virtual void ed();
    virtual void fa(); virtual void fb(); virtual void fc(); virtual void fd();
    virtual void vfn_0x60(); virtual void h(); virtual void i();
    virtual bool Has(VB_5CA960_005CA960 *v); virtual void Add(VB_5CA960_005CA960 *v); virtual void Remove(VB_5CA960_005CA960 *v); };
struct B0_5CA960_005CA960 { virtual void b0_005CA960(); int x; };
struct P_5CA960_005CA960 : B0_5CA960_005CA960, If8_5CA960_005CA960, virtual VB_5CA960_005CA960 {
    void AddToRenderer();
};
extern Reg_5CA960_005CA960 *DAT_00b43dc4_005CA960;
extern Mgr_5CA960_005CA960 *DAT_00b43dd0_005CA960;
#pragma code_seg(".text$005CA960")
void P_5CA960_005CA960::AddToRenderer()
{
    Sel_5CA960_005CA960 *sel = 0;
    DAT_00b43dc4_005CA960->Find(&sel);
    bool ok = true;
    if (sel)
    {
        ok = sel->Test(this);
        if (sel)
        {
            sel->Release();
            sel = 0;
        }
    }
    Mgr_5CA960_005CA960 *m = DAT_00b43dd0_005CA960;
    if (ok)
    {
        Show(2);
        if (!m->Has(this))
            m->Add(this);
    }
    else
    {
        Hide_005CA960(2);
        if (m->Has(this))
            m->Remove(this);
    }
}
#pragma code_seg()
