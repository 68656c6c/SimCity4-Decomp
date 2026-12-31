#define D4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define D16(n) D4(n##a) D4(n##b) D4(n##c) D4(n##d)
struct G152W_00764AD0 { D16(a) D16(b) D16(c) D16(d) D4(e)
    virtual void Act(int a, int b); };
struct G152V_00764AD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void add();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void a0(); virtual void a1(); virtual void a2();
    virtual G152W_00764AD0 *Find(unsigned id); };
struct G152U_00764AD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void a0(); virtual void a1(); virtual void a2();
    virtual G152V_00764AD0 *Get(); };
struct G152T_00764AD0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual G152U_00764AD0 *Get(); };
struct cSC4BudgetUIWinProc_00764AD0 {
    char unknown_0x00[0x10]; G152T_00764AD0 *t; char pad_0x14[0x19d-0x14]; char f19d;
    void HideWindow();
};
#pragma code_seg(".text$00764AD0")
void cSC4BudgetUIWinProc_00764AD0::HideWindow()
{
    G152V_00764AD0 *v = t->Get()->Get();
    v->Find(0xaa3ac001)->Act(1, 0);
    v->Find(0xaa3ac000)->Act(1, 0);
    v->Find(0xaa3ac002)->Act(1, 0);
    v->Find(0xca4c332d)->Act(1, 0);
    f19d = 0;
}
#pragma code_seg()
