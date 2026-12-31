struct cIBud {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual int GetTaxRate(int i); };
struct cSC4BudgetUIWinProc {
    char unknown_0x00[0x14]; cIBud *f14; char pad_0x18[0x198 - 0x18]; int f198;
    void SetAmt_00765800(int id, int v, int f);
    void SetTaxes();
};
#pragma code_seg(".text$00766D00")
void cSC4BudgetUIWinProc::SetTaxes()
{
    int m = f198 ? 12 : 1;
    int i, v, sum = 0;
    for (i = 0; i <= 2; i++) {
        v = f14->GetTaxRate(i) * m;
        SetAmt_00765800(i + 0x300, v, 0);
        sum += v;
    }
    SetAmt_00765800(0x500, sum, 0);
    for (i = 3, sum = 0; i <= 7; i++) {
        v = f14->GetTaxRate(i) * m;
        SetAmt_00765800(i + 0x300, v, 0);
        sum += v;
    }
    SetAmt_00765800(0x501, sum, 0);
    for (i = 8, sum = 0; i <= 11; i++) {
        v = f14->GetTaxRate(i) * m;
        SetAmt_00765800(i + 0x300, v, 0);
        sum += v;
    }
    SetAmt_00765800(0x502, sum, 0);
}
#pragma code_seg()





