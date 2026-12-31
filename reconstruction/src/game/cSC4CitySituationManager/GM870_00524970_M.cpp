struct U_4970 { virtual void QI(int, U_4970 **); virtual void vfn_0x04(); virtual void Release(); };
struct T_4970 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual int F4(int, int, int, int, unsigned, int);
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual int F9(U_4970 *);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual int F21();
};
#pragma code_seg(".text$00524970")
int __cdecl F_4970(int a1, int a2, int a3, U_4970 *a4, unsigned a5, int a6, T_4970 *a7)
{
    if (!a7) return 0;
    unsigned m = a5 & ~1u;
    int x = a7->F21();
    U_4970 *p = 0;
    if (a4) {
        a4->QI(1, &p);
        x = a7->F9(p);
    }
    if (x) {
        int r = a7->F4(a1, a2, a3, x, m, a6);
        if (p) p->Release();
        return r;
    }
    if (p) p->Release();
    return 0;
}
#pragma code_seg()




