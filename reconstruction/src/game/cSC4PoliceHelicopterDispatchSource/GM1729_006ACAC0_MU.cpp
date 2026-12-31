struct Buf44_006ACAC0 { char b[44]; };
struct V6AC_006ACAC0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
    virtual void s10(unsigned a, Buf44_006ACAC0 *b) = 0; };
extern V6AC_006ACAC0 *DAT_00b43d04_006ACAC0;
#pragma code_seg(".text$006ACAC0")
void __stdcall FUN_006acac0_006ACAC0(unsigned a, int b)
{
    Buf44_006ACAC0 l;
    if (DAT_00b43d04_006ACAC0) DAT_00b43d04_006ACAC0->s10(a, &l);
}
#pragma code_seg()
