//@@block 00766D00
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct cIBud { V16 V1 V1 virtual int GetTaxRate(int i); };
struct cSC4BudgetUIWinProc {
    char pad_0xad[0x14]; cIBud *f14; char pad_0x18[0x198 - 0x18]; int f198;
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





